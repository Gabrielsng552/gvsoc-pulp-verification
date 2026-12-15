// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vdummy_ip.h for the primary calling header

#include "Vdummy_ip__pch.h"
#include "Vdummy_ip__Syms.h"
#include "Vdummy_ip___024root.h"

#ifdef VL_DEBUG
VL_ATTR_COLD void Vdummy_ip___024root___dump_triggers__ico(Vdummy_ip___024root* vlSelf);
#endif  // VL_DEBUG

void Vdummy_ip___024root___eval_triggers__ico(Vdummy_ip___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdummy_ip__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdummy_ip___024root___eval_triggers__ico\n"); );
    // Body
    vlSelf->__VicoTriggered.set(0U, (IData)(vlSelf->__VicoFirstIteration));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vdummy_ip___024root___dump_triggers__ico(vlSelf);
    }
#endif
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vdummy_ip___024root___dump_triggers__act(Vdummy_ip___024root* vlSelf);
#endif  // VL_DEBUG

void Vdummy_ip___024root___eval_triggers__act(Vdummy_ip___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdummy_ip__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdummy_ip___024root___eval_triggers__act\n"); );
    // Body
    vlSelf->__VactTriggered.set(0U, (((IData)(vlSelf->pclk) 
                                      & (~ (IData)(vlSelf->__Vtrigprevexpr___TOP__pclk__0))) 
                                     | ((~ (IData)(vlSelf->presetn)) 
                                        & (IData)(vlSelf->__Vtrigprevexpr___TOP__presetn__0))));
    vlSelf->__Vtrigprevexpr___TOP__pclk__0 = vlSelf->pclk;
    vlSelf->__Vtrigprevexpr___TOP__presetn__0 = vlSelf->presetn;
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vdummy_ip___024root___dump_triggers__act(vlSelf);
    }
#endif
}
