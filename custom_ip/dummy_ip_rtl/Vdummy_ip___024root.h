// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vdummy_ip.h for the primary calling header

#ifndef VERILATED_VDUMMY_IP___024ROOT_H_
#define VERILATED_VDUMMY_IP___024ROOT_H_  // guard

#include "verilated.h"


class Vdummy_ip__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vdummy_ip___024root final : public VerilatedModule {
  public:

    // DESIGN SPECIFIC STATE
    VL_IN8(pclk,0,0);
    VL_IN8(presetn,0,0);
    VL_IN8(psel,0,0);
    VL_IN8(penable,0,0);
    VL_IN8(pwrite,0,0);
    VL_OUT8(pready,0,0);
    CData/*0:0*/ __VstlFirstIteration;
    CData/*0:0*/ __VicoFirstIteration;
    CData/*0:0*/ __Vtrigprevexpr___TOP__pclk__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__presetn__0;
    CData/*0:0*/ __VactContinue;
    VL_IN(paddr,31,0);
    VL_IN(pwdata,31,0);
    VL_OUT(prdata,31,0);
    IData/*31:0*/ dummy_ip__DOT__reg_value;
    IData/*31:0*/ __VactIterCount;
    VlTriggerVec<1> __VstlTriggered;
    VlTriggerVec<1> __VicoTriggered;
    VlTriggerVec<1> __VactTriggered;
    VlTriggerVec<1> __VnbaTriggered;

    // INTERNAL VARIABLES
    Vdummy_ip__Syms* const vlSymsp;

    // CONSTRUCTORS
    Vdummy_ip___024root(Vdummy_ip__Syms* symsp, const char* v__name);
    ~Vdummy_ip___024root();
    VL_UNCOPYABLE(Vdummy_ip___024root);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
