#pragma once

#include <cstdint>

// A hook on one call instruction of the game's, not on the routine it calls: the loader's InstallInlineHook over the
// five bytes of a `call rel32`. Other plugins hook the entries of the routines the game calls everywhere (the item
// free, the item notice, the cube's product routine), and the loader takes one hook a routine; the game's own call of
// such a routine in the one place a switch acts is the plugin's alone.
//
// The loader's hook is a jump (to its relay, then to the detour), so the detour is entered with the stack as it is at
// the call: no return address on it. The thunk pushes the call's own return address (`resume`: the call's address
// plus five, set before the hook goes in) and jumps to `impl`. The impl is then entered exactly as the routine the
// call names would have been: its arguments in the registers and the stack slots the game filled for the call, the
// stack aligned as at any call, its return address the instruction after the call. It returns there (what it returns
// is what the call returned), and a stack walk goes from it straight into the game's routine. The impl calls the
// routine itself, at its entry, when the game's call is to be made: another plugin's hook there runs as it would have.
//
// `resume` and `impl` must be extern "C" (their names are the assembler's); define `resume` once, as a uintptr_t.
#define D2RCC_CALL_SITE_THUNK(thunk, resume, impl)          \
  extern "C" uintptr_t resume;                              \
  extern "C" __attribute__((naked)) void thunk() noexcept { \
    asm("pushq " #resume "(%rip)\n\t"                       \
        "jmp " #impl);                                      \
  }
