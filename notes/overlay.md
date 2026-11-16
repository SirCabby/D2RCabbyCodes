# The panel's renderer

How the panel and the health bars reach the screen: the D3D12 device the renderer takes, where the game's frames go
and what has taken them past the panel's Present hooks (frame generation in the driver, RTSS), and ReShade and
other dxgi.dll wrappers. These were among CLAUDE.md's loader facts; src/overlay_d3d12.cpp is the code.

- The panel's D3D12 device: the renderer asks the game's swap chain for it (GetDevice with ID3D12Device), which
  answered under Proton and on Windows 11 25H2 (the laptop, build 26200), and since 2026-10-22 takes its command
  queue's (D3D12's own GetDevice) when the swap chain gives none. Every way out of the renderer says why, once
  ("dx12: the panel is not drawn: ...", "dx12: the game's swap chain gives no D3D12 device ..."), and "dx12: panel
  renderer ready" says whose device it took.
- Where the game's frames go (2026-10-22). A customer's Windows 11 26H2 (build 26300) had every site and hook in, the
  game's swap chain found at the main menu ("the game presents through swap chain ... seen as it was made") and F7
  toggling the panel in a game, with 1.2.0 and again with 1.2.1, and no "dx12:" line at all: with 1.2.1, whose every
  renderer exit logs, that means no frame of that swap chain reached the renderer after the menu. The game presents
  in one place (its Prism renderer's pm_dxgi::Instance::Present, 0x109F4C0: `call [rax+0x40]`, vtable slot 8, flags
  0 or 0x200 allow tearing), so the frames left the hook's view between the game and DXGI. The likeliest cause is
  frame generation in the display driver: NVIDIA Smooth Motion (nvpresent64.dll, Detours hooks) is reported to keep
  the game's swap chain on a window nobody sees and present the game's frames and its own through a second swap
  chain, from another thread (Dalamud issue 2190, BG3SE issue 607); overlays and OptiScaler's frame generation change
  the path the same way. Not confirmed for that customer: 1.2.1's log had no counts. Since then the hooks count what
  comes through them, and the panel follows the frames: when the panel's swap chain has not presented through the
  hook for a second, or presents to another window than the game's, and another swap chain presents to the game's
  window (or to a visible window of the process exactly as large) on a known queue, the renderer is made again on
  that one ("overlay: the game's frames now reach the screen through swap chain ... - the panel follows them"). A
  swap chain made where the panel's was (the game's made again, same pointer) starts the panel over ("the game made
  its swap chain again, where the last one was"); without that check a harness run drew with the old renderer into
  the new one ("the next back buffer (2) is past the 2 it has"). The back buffer is taken for each frame alone (a
  reference kept would make a ResizeBuffers fail that the hook does not see), and a changed format or buffer count
  makes the renderer again instead of stopping the panel. The toggle key's line says what came through the hooks
  ("panel opened by the toggle key (the Present hooks saw N frames, the panel's swap chain's last X ms ago)"), the
  log names the GPU once ("overlay: the game renders on ..."), and when the panel is up and nothing has been drawn
  for a second the watchdog writes one account (warnings): the counts and threads, whether the Present and Present1
  entries are still as the hook left them and where their jumps lead, what the panel's swap chain's own vtable
  holds, and the modules from outside Windows' own folders (the driver store's, overlays'). Checked without the game
  (scratchpad harness hov/, wine's D3D12 on the RTX 3090): discovery, frames drawn, a resize and a format change with
  the panel up, a second window's swap chain refused, the game's swap chain made again at the same address and at
  another, frames from another thread, the account.
- Where the game's frames go, next (2026-10-23). The customer's next log was 1.2.1 again ("CabbyCodes v1.2.1 loading:
  ..., scope mod"), so 1.2.2 never ran: the D2RMM fork keeps a plugin imported in its Plugins tab in its own folder
  (`<D2RMM>\d2rloader\<the zip's top folder>`; an import of the same name takes the old one's place) and copies it
  into `<game>\mods\<mod>\d2rloader` only when Install Mods runs (applyManagedD2RLoaderPackages, with the mods'
  files, after that folder is emptied), so an import alone changes nothing in the game. The READMEs say so now.
  What the next build adds:
  - where dxgi.dll and d3d12.dll come from ("overlay: dxgi.dll ... (C:\WINDOWS\SYSTEM32\dxgi.dll), d3d12.dll ...
    (...)"; when the game has loaded none yet the plugin loads dxgi.dll by name, as the game does, and System32's
    d3d12.dll by full path: see ReShade below), and the runtime the game's
    command queue belongs to ("overlay: the game's command queue is the D3D12 runtime's in ...\D3D12Core.dll").
    The game has a second way to present. pm_dx12::CmdQueue::Present (0x10FACA0, vtable 0x1E520F8) presents
    through ID3D12CommandQueueDownlevel, without DXGI, when its queue answers that interface (queue +0xB8, asked
    for as the queue is made, 0x10DCBB1, IID 38A8C5EF-7CCB-4E81-914F-A6E9D072C494; the answer is not checked).
    pm_dx12::Device::InitSwapChain (0x10FA0C0) then makes no DXGI swap chain (the device's +0x70,
    ID3D12DeviceDownlevel). Only D3D12 on Windows 7's runtime answers those. The game folder ships it: d3d12.dll
    "Direct3D 12 Runtime for Windows 7" 10.0.17763.1000, with dxilconv7.dll. The game's loader 0x10F8540 runs
    LoadLibraryW of a configured path, else of "d3d12.dll", and only when that fails LoadLibraryExW("d3d12.dll",
    LOAD_LIBRARY_SEARCH_SYSTEM32). Windows 10's and 11's System32 d3d12.dll and D3D12Core.dll have neither
    interface. A queue that answers it is a warning ("overlay: the game's command queue is D3D12 on Windows 7's ...
    past the panel's hooks"). The customer's game made a DXGI swap chain and presented through it at the menu, so
    it was not on that path;
  - (dropped 2026-10-23, never released) a hook made again over another hooker's jump with a MinHook routine of
    ours (MH_RecreateHook), while the panel was up and no frame came through. Against RTSS it could not hold (below),
    and in front of a hooker that does keep the panel's jump it would have looped (the old relay still led to the
    hook, whose new trampoline led back to that hooker).
- Where the game's frames went: RTSS (2026-10-23, the same customer's 1.2.2 log, which has the account above). RTSS
  (RivaTuner Statistics Server, MSI Afterburner's on-screen display; rtsshooks64.dll among the modules) had Present's
  entry: "Present's entry was written over since: it jumps to 0x7FFA28FC0000, then RTSSHooks64.dll+0x72F20 (not the
  panel's hook)", Present1's was the panel's still, the swap chain's table untouched, and the Present hooks saw 1 frame
  in all (the menu's first). RTSS's author has said that RTSS puts its own jump back inside its hook when it finds it
  moved, which takes a hook put over it out of the chain (OBS forum, "Detours based injection in 27.1.0 and
  compatibility with third party hooks"); RTSS has a compatibility option with Microsoft Detours that lets both stay.
  So the panel never showed for anyone running RTSS. The game hands every frame to DXGI through one routine of its
  renderer, pm_dxgi::Instance::Present (0x109F4C0), whose `call [rax+40h]` is IDXGISwapChain::Present: it is hooked
  through the loader (approved 2026-10-23), and when it has handed on 8 frames in a row with no present at all
  through the panel's Present hooks, the panel and the health bars are drawn there, before the game's call of
  Present (into the system's swap chain a wrapper's wraps, when ReShade's says), until a present comes through the
  hooks again; a frame the routine drew into that comes through a hook after all is not drawn twice ("overlay: the
  game's frames go to DXGI past the panel's Present hooks (8 in a row; Present's entry ...) - the panel is drawn from
  the game's present routine", and "presents come through the panel's Present hooks again - they draw the panel").
  Where the hooks are not passed by they keep drawing (beneath ReShade, after its effects). The toggle key's line and
  the account give the routine's counts. Checked: the site over the dump (once, 74 bytes, 130 of 131 sites usable).
  The overlay harness with a stand-in for RTSS (scratchpad rt/: its own MinHook copy, its names renamed, hooks
  Present before the overlay installs and puts its jump back when it finds it moved) is built; it was not run, as the
  test machine's GPU had failed (an Xid 51 from gamescope at 20:55 that day, "Reset required" for every new Vulkan
  device until a reboot).
- ReShade and other dxgi.dll wrappers (2026-10-23; reported as "someone messaged me saying that they can't use this
  mod in combination with ReShade, which adds a dxgi.dll file"). The game asks for dxgi.dll by name
  (pm_dxgi::Instance::Init 0x109E230: LoadLibraryW(L"dxgi.dll"), then CreateDXGIFactory1 / CreateDXGIFactory2 from
  that handle), so the game folder comes first (the process is D2RLoader.exe, which stands there): a dxgi.dll put
  there by ReShade's installer is the game's DXGI. Until 2026-10-23 (1.2.2 and before) the overlay loaded System32's
  dxgi.dll by full path at its install, 0.7 s before the game asks, and Windows hands out a DLL already loaded under
  the name asked for, whatever folder it came from: the game was handed System32's, and ReShade never loaded (D2RCore
  loads no dxgi.dll or d3d12.dll of its own). Now the overlay loads dxgi.dll by name, as the game does (System32's
  only when that one does not load); d3d12.dll stays System32's by full path (the Windows 7 runtime the game folder
  ships, see above).
  What ReShade (as dxgi.dll) does, read in its source (github.com/crosire/reshade) and seen in its log:
  - it function-hooks System32's d3d12.dll exports once that is loaded: D3D12CreateDevice hands out its D3D12Device
    proxy, whose queues are D3D12CommandQueue proxies (a device is one per adapter: a proxy is found again by the
    private data it sets on the real device);
  - its CreateDXGIFactory1 / 2 hand out a DXGIFactory proxy (from 6.5; before, and with the Ubisoft overlay loaded,
    vtable hooks on the real factory's CreateSwapChain* entries), whose CreateSwapChainForHwnd hands the real one the
    queue its proxy wraps and wraps the swap chain made in its DXGISwapChain. That one's Present runs ReShade's effects
    and overlay, then calls the system's Present. A swap chain made with a real queue is not wrapped ("Skipping swap
    chain because it was created without a proxy Direct3D device");
  - from 6.6.0 its proxies answer QueryInterface for IID_UnwrappedObject {7F2C9A11-3B4E-4D6A-812F-5E9CD37A1B42} with the
    object they wrap (a reference added); unknown interfaces otherwise go to the wrapped object.
  The probe asks its factory and device for IID_UnwrappedObject. When both answer, the probe is made of the system's
  objects (the queue made on the real device, the swap chain by the real factory: ReShade sees none of it), the hooks
  go on the system's swap chain and factory classes beneath ReShade, and the game's swap chain is seen being made as
  the system's one (ReShade's proxy calls the real CreateSwapChainForHwnd with the real queue) and presents through
  the real Present after ReShade's work: the panel is drawn on top of ReShade's effects, with the real device and
  queue. With ReShade before 6.6 the probe is ReShade's (it makes a runtime for the probe window and lets it go at
  once), the hooks go on ReShade's DXGISwapChain and DXGIFactory methods, and the panel is drawn through ReShade's
  proxies before ReShade's work (its effects go over it). A swap chain seen being made by hooks in front of a
  wrapper's also has its unwrapped pair kept (remember). The log says which ("overlay: the game's dxgi.dll is not the
  system's but ReShade 6.8.0 - ...", then "ReShade 6.8.0 hands out the objects it wraps - the panel's hooks are on the
  system's swap chain beneath it, ..." or "the swap chain class hooked is ReShade 6.5.1's own - the panel is drawn
  before its work on each frame ..."). Wine (Proton) differs from Windows in one thing that matters: its loader keeps
  a one-entry cache of the module looked at last (ntdll loader.c, cached_modref: set by every lookup by handle, base
  name, full name or file id), which a lookup by name asks before its hash table. After ReShade had loaded System32's
  dxgi.dll behind it during the probe (at its first export call) and the log had looked at that one, the harness's
  "game" asking for "dxgi.dll" got System32's, with ReShade's device and queue proxies from its d3d12 hooks, and wine's
  DXGI handed a proxy queue read address 0. The overlay looks at the game's own dxgi.dll last (a GetProcAddress), so
  that the cache holds it, and when "dxgi.dll" already answers with the system's as it installs (the game made a
  factory first), it takes ReShade's module (the one that exports ReShadeVersion) when that is a dxgi.dll; Windows
  walks its hash table in load order and gives the first loaded either way.
  Checked under wine 11.19 (scratchpad hov/rs_harness.cpp: the overlay installs first, as the worker does, or after
  the game loaded dxgi.dll, or after it made a factory with Wine's cache left on the system's dxgi.dll; then the
  game's factory, device, queue and swap chain through ReShade's DLL, 1.5 s of presents with the panel up, a resize,
  the panel down and up again) with ReShade 6.8.0, 6.6.2, 6.5.1 and 6.4.1 (the official signed builds, from their
  setup programs' zip): ReShade loaded, its runtime made on the game's swap chain, the panel drawn on every frame in
  every case; the old way (System32's dxgi.dll first) kept ReShade out. The no-wrapper harness (hov/harness.cpp) as
  before.
- The mouse cursor over the panel (2026-11-07; reported as "there seems to be a mouse flicker when the imgui window
  is open"). From the first release the window subclass answered WM_SETCURSOR over the panel (HTCLIENT, ImGui
  wanting the mouse) with the system's arrow and kept the message from the game. The game sets the system's cursor at
  every frame itself (the record: the game's cursor draw, the window's cursor): its hand, from its cursor draw
  routine, whenever the mouse is in the window's client area. So the arrow lasted until the game's next frame and came
  back at the next mouse move: with the mouse still, the hand; moving, the two in turn. Now the cursor is the game's
  over the panel too: WM_SETCURSOR goes on to the game, and the panel sets no cursor (ImGui's NoMouseCursorChange, as
  before). While the game draws a cursor into its frame itself (an item held on the cursor, a controller's cursor) or
  draws none, it sets none of the system's (SetCursor(NULL), at every frame), and its own lies beneath the panel. Then,
  and only while the mouse is over one of the panel's windows (ImGui's window under the mouse before a modal's clear,
  HoveredWindowBeforeClear) and the game's window has the focus, ImGui draws a cursor there (io.MouseDrawCursor, in
  the panel's frame): GetCursorInfo shows no cursor (no handle, or not showing; never for touch or pen input,
  CURSOR_SUPPRESSED). Where the system shows the game's hand ImGui draws none, so there are never two. The log says it
  once a run: "overlay: the game shows no cursor of the system's over the panel (...) - the panel draws one there".
  GetCursorInfo is asked only while the mouse is over the panel, once a frame. An arrow that held over the panel would
  take a hook on the game's cursor setter (0x120CC90, its one call of SetCursor), which was not asked for; this way
  needs none.
