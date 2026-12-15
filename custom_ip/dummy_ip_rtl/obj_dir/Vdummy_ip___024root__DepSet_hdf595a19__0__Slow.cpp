// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vdummy_ip.h for the primary calling header

#include "Vdummy_ip__pch.h"
#include "Vdummy_ip___024root.h"

VL_ATTR_COLD void Vdummy_ip___024root___eval_static(Vdummy_ip___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdummy_ip__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdummy_ip___024root___eval_static\n"); );
}

VL_ATTR_COLD void Vdummy_ip___024root___eval_initial__TOP(Vdummy_ip___024root* vlSelf);

VL_ATTR_COLD void Vdummy_ip___024root___eval_initial(Vdummy_ip___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdummy_ip__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdummy_ip___024root___eval_initial\n"); );
    // Body
    Vdummy_ip___024root___eval_initial__TOP(vlSelf);
    vlSelf->__Vtrigprevexpr___TOP__pclk__0 = vlSelf->pclk;
    vlSelf->__Vtrigprevexpr___TOP__presetn__0 = vlSelf->presetn;
}

VL_ATTR_COLD void Vdummy_ip___024root___eval_initial__TOP(Vdummy_ip___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdummy_ip__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdummy_ip___024root___eval_initial__TOP\n"); );
    // Body
    vlSelf->pready = 1U;
}

VL_ATTR_COLD void Vdummy_ip___024root___eval_final(Vdummy_ip___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdummy_ip__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdummy_ip___024root___eval_final\n"); );
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vdummy_ip___024root___dump_triggers__stl(Vdummy_ip___024root* vlSelf);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vdummy_ip___024root___eval_phase__stl(Vdummy_ip___024root* vlSelf);

VL_ATTR_COLD void Vdummy_ip___024root___eval_settle(Vdummy_ip___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdummy_ip__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdummy_ip___024root___eval_settle\n"); );
    // Init
    IData/*31:0*/ __VstlIterCount;
    CData/*0:0*/ __VstlContinue;
    // Body
    __VstlIterCount = 0U;
    vlSelf->__VstlFirstIteration = 1U;
    __VstlContinue = 1U;
    while (__VstlContinue) {
        if (VL_UNLIKELY((0x64U < __VstlIterCount))) {
#ifdef VL_DEBUG
            Vdummy_ip___024root___dump_triggers__stl(vlSelf);
#endif
            VL_FATAL_MT("dummy_ip.v", 1, "", "Settle region did not converge.");
        }
        __VstlIterCount = ((IData)(1U) + __VstlIterCount);
        __VstlContinue = 0U;
        if (Vdummy_ip___024root___eval_phase__stl(vlSelf)) {
            __VstlContinue = 1U;
        }
        vlSelf->__VstlFirstIteration = 0U;
    }
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vdummy_ip___024root___dump_triggers__stl(Vdummy_ip___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdummy_ip__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdummy_ip___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VstlTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VstlTriggered.word(0U))) {
        VL_DBG_MSGF("         'stl' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

void Vdummy_ip___024root___ico_sequent__TOP__0(Vdummy_ip___024root* vlSelf);

VL_ATTR_COLD void Vdummy_ip___024root___eval_stl(Vdummy_ip___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdummy_ip__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdummy_ip___024root___eval_stl\n"); );
    // Body
    if ((1ULL & vlSelf->__VstlTriggered.word(0U))) {
        Vdummy_ip___024root___ico_sequent__TOP__0(vlSelf);
    }
}

VL_ATTR_COLD void Vdummy_ip___024root___eval_triggers__stl(Vdummy_ip___024root* vlSelf);

VL_ATTR_COLD bool Vdummy_ip___024root___eval_phase__stl(Vdummy_ip___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdummy_ip__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdummy_ip___024root___eval_phase__stl\n"); );
    // Init
    CData/*0:0*/ __VstlExecute;
    // Body
    Vdummy_ip___024root___eval_triggers__stl(vlSelf);
    __VstlExecute = vlSelf->__VstlTriggered.any();
    if (__VstlExecute) {
        Vdummy_ip___024root___eval_stl(vlSelf);
    }
    return (__VstlExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vdummy_ip___024root___dump_triggers__ico(Vdummy_ip___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdummy_ip__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdummy_ip___024root___dump_triggers__ico\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VicoTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VicoTriggered.word(0U))) {
        VL_DBG_MSGF("         'ico' region trigger index 0 is active: Internal 'ico' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void Vdummy_ip___024root___dump_triggers__act(Vdummy_ip___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdummy_ip__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdummy_ip___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VactTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 0 is active: @(posedge pclk or negedge presetn)\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void Vdummy_ip___024root___dump_triggers__nba(Vdummy_ip___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdummy_ip__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdummy_ip___024root___dump_triggers__nba\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VnbaTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 0 is active: @(posedge pclk or negedge presetn)\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vdummy_ip___024root___ctor_var_reset(Vdummy_ip___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdummy_ip__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdummy_ip___024root___ctor_var_reset\n"); );
    // Body
    vlSelf->pclk = VL_RAND_RESET_I(1);
    vlSelf->presetn = VL_RAND_RESET_I(1);
    vlSelf->psel = VL_RAND_RESET_I(1);
    vlSelf->penable = VL_RAND_RESET_I(1);
    vlSelf->pwrite = VL_RAND_RESET_I(1);
    vlSelf->paddr = VL_RAND_RESET_I(32);
    vlSelf->pwdata = VL_RAND_RESET_I(32);
    vlSelf->prdata = VL_RAND_RESET_I(32);
    vlSelf->pready = VL_RAND_RESET_I(1);
    vlSelf->dummy_ip__DOT__reg_value = VL_RAND_RESET_I(32);
    vlSelf->__Vtrigprevexpr___TOP__pclk__0 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__presetn__0 = VL_RAND_RESET_I(1);
}
