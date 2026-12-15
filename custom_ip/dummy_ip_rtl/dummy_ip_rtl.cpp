#include <vp/vp.hpp>
#include <vp/itf/io.hpp>
#include "Vdummy_ip.h"
#include "verilated.h"

class DummyIpRtl : public vp::Component
{
public:
    DummyIpRtl(vp::ComponentConf &config);
    ~DummyIpRtl();
    void reset(bool active) override;

private:
    static vp::IoReqStatus req(vp::Block *__this, vp::IoReq *req);
    void tick_clock();

    vp::Trace trace;
    vp::IoSlave in;
    Vdummy_ip *top;
};

DummyIpRtl::DummyIpRtl(vp::ComponentConf &config) : vp::Component(config)
{
    traces.new_trace("trace", &trace, vp::DEBUG);
    in.set_req_meth(&DummyIpRtl::req);
    new_slave_port("input", &in);

    // Inisialisasi sinyal awal modul Verilator
    top = new Vdummy_ip();
    top->pclk = 0;
    top->presetn = 1;
    top->psel = 0;
    top->penable = 0;
    top->pwrite = 0;
    top->paddr = 0;
    top->pwdata = 0;
    top->eval();
}

DummyIpRtl::~DummyIpRtl()
{
    delete top;
}

// Bangkitkan 1 siklus penuh clock (posedge lalu negedge)
void DummyIpRtl::tick_clock()
{
    top->pclk = 1;
    top->eval();
    top->pclk = 0;
    top->eval();
}

void DummyIpRtl::reset(bool active)
{
    top->presetn = active ? 0 : 1;
    top->psel = 0;
    top->penable = 0;
    tick_clock();
}

vp::IoReqStatus DummyIpRtl::req(vp::Block *__this, vp::IoReq *req)
{
    DummyIpRtl *_this = (DummyIpRtl *)__this;
    uint64_t offset = req->get_addr();
    bool is_write = req->get_is_write();
    uint8_t *data = req->get_data();

    if (req->get_size() != 4) return vp::IO_REQ_INVALID;

    // 1. Fase SETUP bus APB
    _this->top->paddr   = (uint32_t)offset;
    _this->top->pwrite  = is_write ? 1 : 0;
    _this->top->psel    = 1;
    _this->top->penable = 0;
    if (is_write) _this->top->pwdata = *(uint32_t *)data;
    _this->tick_clock();

    // 2. Fase ACCESS bus APB
    _this->top->penable = 1;
    _this->tick_clock();

    if (is_write) {
        _this->trace.msg(vp::Trace::LEVEL_INFO, "RTL WRITE offset 0x%lx: 0x%08x\n", offset, *(uint32_t *)data);
    } else {
        *(uint32_t *)data = _this->top->prdata;
        _this->trace.msg(vp::Trace::LEVEL_INFO, "RTL READ  offset 0x%lx: 0x%08x\n", offset, *(uint32_t *)data);
    }

    // 3. Fase IDLE bus APB
    _this->top->psel    = 0;
    _this->top->penable = 0;
    _this->top->pwrite  = 0;
    _this->tick_clock();

    return vp::IO_REQ_OK;
}

extern "C" vp::Component *gv_new(vp::ComponentConf &config)
{
    return new DummyIpRtl(config);
}
