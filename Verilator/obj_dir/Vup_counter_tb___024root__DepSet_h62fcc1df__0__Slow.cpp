// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vup_counter_tb.h for the primary calling header

#include "Vup_counter_tb__pch.h"
#include "Vup_counter_tb__Syms.h"
#include "Vup_counter_tb___024root.h"

VL_ATTR_COLD void Vup_counter_tb___024root___eval_initial__TOP(Vup_counter_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vup_counter_tb___024root___eval_initial__TOP\n"); );
    Vup_counter_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Init
    VlWide<4>/*127:0*/ __Vtemp_1;
    // Body
    __Vtemp_1[0U] = 0x2e766364U;
    __Vtemp_1[1U] = 0x6e746572U;
    __Vtemp_1[2U] = 0x5f636f75U;
    __Vtemp_1[3U] = 0x7570U;
    vlSymsp->_vm_contextp__->dumpfile(VL_CVT_PACK_STR_NW(4, __Vtemp_1));
    vlSymsp->_traceDumpOpen();
}
