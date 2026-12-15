// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Model implementation (design independent parts)

#include "Vdummy_ip__pch.h"

//============================================================
// Constructors

Vdummy_ip::Vdummy_ip(VerilatedContext* _vcontextp__, const char* _vcname__)
    : VerilatedModel{*_vcontextp__}
    , vlSymsp{new Vdummy_ip__Syms(contextp(), _vcname__, this)}
    , pclk{vlSymsp->TOP.pclk}
    , presetn{vlSymsp->TOP.presetn}
    , psel{vlSymsp->TOP.psel}
    , penable{vlSymsp->TOP.penable}
    , pwrite{vlSymsp->TOP.pwrite}
    , pready{vlSymsp->TOP.pready}
    , paddr{vlSymsp->TOP.paddr}
    , pwdata{vlSymsp->TOP.pwdata}
    , prdata{vlSymsp->TOP.prdata}
    , rootp{&(vlSymsp->TOP)}
{
    // Register model with the context
    contextp()->addModel(this);
}

Vdummy_ip::Vdummy_ip(const char* _vcname__)
    : Vdummy_ip(Verilated::threadContextp(), _vcname__)
{
}

//============================================================
// Destructor

Vdummy_ip::~Vdummy_ip() {
    delete vlSymsp;
}

//============================================================
// Evaluation function

#ifdef VL_DEBUG
void Vdummy_ip___024root___eval_debug_assertions(Vdummy_ip___024root* vlSelf);
#endif  // VL_DEBUG
void Vdummy_ip___024root___eval_static(Vdummy_ip___024root* vlSelf);
void Vdummy_ip___024root___eval_initial(Vdummy_ip___024root* vlSelf);
void Vdummy_ip___024root___eval_settle(Vdummy_ip___024root* vlSelf);
void Vdummy_ip___024root___eval(Vdummy_ip___024root* vlSelf);

void Vdummy_ip::eval_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+++++TOP Evaluate Vdummy_ip::eval_step\n"); );
#ifdef VL_DEBUG
    // Debug assertions
    Vdummy_ip___024root___eval_debug_assertions(&(vlSymsp->TOP));
#endif  // VL_DEBUG
    vlSymsp->__Vm_deleter.deleteAll();
    if (VL_UNLIKELY(!vlSymsp->__Vm_didInit)) {
        vlSymsp->__Vm_didInit = true;
        VL_DEBUG_IF(VL_DBG_MSGF("+ Initial\n"););
        Vdummy_ip___024root___eval_static(&(vlSymsp->TOP));
        Vdummy_ip___024root___eval_initial(&(vlSymsp->TOP));
        Vdummy_ip___024root___eval_settle(&(vlSymsp->TOP));
    }
    VL_DEBUG_IF(VL_DBG_MSGF("+ Eval\n"););
    Vdummy_ip___024root___eval(&(vlSymsp->TOP));
    // Evaluate cleanup
    Verilated::endOfEval(vlSymsp->__Vm_evalMsgQp);
}

//============================================================
// Events and timing
bool Vdummy_ip::eventsPending() { return false; }

uint64_t Vdummy_ip::nextTimeSlot() {
    VL_FATAL_MT(__FILE__, __LINE__, "", "%Error: No delays in the design");
    return 0;
}

//============================================================
// Utilities

const char* Vdummy_ip::name() const {
    return vlSymsp->name();
}

//============================================================
// Invoke final blocks

void Vdummy_ip___024root___eval_final(Vdummy_ip___024root* vlSelf);

VL_ATTR_COLD void Vdummy_ip::final() {
    Vdummy_ip___024root___eval_final(&(vlSymsp->TOP));
}

//============================================================
// Implementations of abstract methods from VerilatedModel

const char* Vdummy_ip::hierName() const { return vlSymsp->name(); }
const char* Vdummy_ip::modelName() const { return "Vdummy_ip"; }
unsigned Vdummy_ip::threads() const { return 1; }
void Vdummy_ip::prepareClone() const { contextp()->prepareClone(); }
void Vdummy_ip::atClone() const {
    contextp()->threadPoolpOnClone();
}

//============================================================
// Trace configuration

VL_ATTR_COLD void Vdummy_ip::trace(VerilatedVcdC* tfp, int levels, int options) {
    vl_fatal(__FILE__, __LINE__, __FILE__,"'Vdummy_ip::trace()' called on model that was Verilated without --trace option");
}
