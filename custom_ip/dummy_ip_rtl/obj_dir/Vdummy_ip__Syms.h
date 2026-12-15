// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table internal header
//
// Internal details; most calling programs do not need this header,
// unless using verilator public meta comments.

#ifndef VERILATED_VDUMMY_IP__SYMS_H_
#define VERILATED_VDUMMY_IP__SYMS_H_  // guard

#include "verilated.h"

// INCLUDE MODEL CLASS

#include "Vdummy_ip.h"

// INCLUDE MODULE CLASSES
#include "Vdummy_ip___024root.h"

// SYMS CLASS (contains all model state)
class alignas(VL_CACHE_LINE_BYTES)Vdummy_ip__Syms final : public VerilatedSyms {
  public:
    // INTERNAL STATE
    Vdummy_ip* const __Vm_modelp;
    VlDeleter __Vm_deleter;
    bool __Vm_didInit = false;

    // MODULE INSTANCE STATE
    Vdummy_ip___024root            TOP;

    // CONSTRUCTORS
    Vdummy_ip__Syms(VerilatedContext* contextp, const char* namep, Vdummy_ip* modelp);
    ~Vdummy_ip__Syms();

    // METHODS
    const char* name() { return TOP.name(); }
};

#endif  // guard
