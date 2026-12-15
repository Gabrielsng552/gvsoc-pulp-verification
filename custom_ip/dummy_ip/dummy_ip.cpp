#include <vp/vp.hpp>      // Header inti GVSoC untuk kelas dasar komponen dan simulasi
#include <vp/itf/io.hpp>  // Header antarmuka I/O (vp::IoSlave dan struktur paket vp::IoReq)
#include <cstdint>        // Header standar C++ untuk tipe data integer dengan ukuran tetap (uint32_t, uint64_t)

// 1. DEKLARASI KELAS KOMPONEN SLAVE
// Inherit dari vp::Component agar class ini dikenali oleh engine simulator GVSoC sebagai model yang valid.
class DummyIp : public vp::Component
{
public:
    DummyIp(vp::ComponentConf &config);

private:
    // Fungsi callback handler yang otomatis dipanggil setiap kali ada transaksi I/O masuk.
    // Dideklarasikan 'static' agar alamat fungsinya dapat didaftarkan sebagai function pointer.
    static vp::IoReqStatus req(vp::Block *__this, vp::IoReq *req);

    vp::IoSlave input;    // Instansiasi objek port I/O berjenis Slave untuk menerima request (RX)
    uint32_t reg_value;   // Variabel internal 32-bit untuk menyimpan dan memantulkan data (buffer/register)
};

// 2. KONSTRUKTOR (INISIALISASI PORT & VARIABEL)
DummyIp::DummyIp(vp::ComponentConf &config)
    : vp::Component(config)
{
    // Menghubungkan port slave 'input' dengan fungsi handler DummyIp::req
    input.set_req_meth(&DummyIp::req);

    // Mendaftarkan port slave ke sistem routing GVSoC dengan identifier string "input".
    // String "input" ini harus sama persis dengan nama port yang didefinisikan di wrapper Python.
    new_slave_port("input", &input);

    // Inisialisasi nilai awal variabel penyimpan data ke 0
    reg_value = 0;
}

// 3. HANDLER TRANSAKSI I/O (LOGIKA UTAMA SLAVE / LOOPBACK)
vp::IoReqStatus DummyIp::req(vp::Block *__this, vp::IoReq *req)
{
    // Type-casting pointer generic vp::Block* kembali menjadi pointer DummyIp*
    // Diperlukan karena fungsi 'req' bersifat static sehingga tidak punya pointer 'this' bawaan.
    DummyIp *_this = static_cast<DummyIp *>(__this);

    // Mengekstrak parameter metadata dari paket transaksi IoReq yang dikirim oleh Master
    uint64_t offset = req->get_addr();       // Alamat offset memori tujuan
    uint8_t *data = req->get_data();         // Pointer menuju buffer data (dalam bentuk array byte)
    uint64_t size = req->get_size();         // Ukuran data transaksi (dalam satuan byte)
    bool is_write = req->get_is_write();     // Flag operasi: true = Write, false = Read

    // Validasi request: hanya menerima akses pada offset 0x0 dengan ukuran tepat 32-bit (4 byte).
    // Jika tidak sesuai, kembalikan status error IO_REQ_INVALID ke Master.
    if (offset != 0 || size != sizeof(uint32_t))
    {
        return vp::IO_REQ_INVALID;
    }

    // Eksekusi operasi baca atau tulis
    if (is_write)
    {
        // Operasi WRITE: casting pointer byte 'data' menjadi uint32_t*, lalu salin nilainya ke reg_value
        _this->reg_value = *reinterpret_cast<uint32_t *>(data);
    }
    else
    {
        // Operasi READ (Echo): salin nilai yang tersimpan di reg_value kembali ke buffer 'data' milik Master
        *reinterpret_cast<uint32_t *>(data) = _this->reg_value;
    }

    // Mengembalikan status sukses ke Master bahwa transaksi telah selesai diproses
    return vp::IO_REQ_OK;
}

// 4. FACTORY FUNCTION / ENTRY POINT SIMULATOR
// Menggunakan extern "C" untuk mencegah C++ name mangling saat proses kompilasi.
// Engine GVSoC mencari simbol 'gv_new' ini saat memuat shared library (.so) untuk membuat instance objek.
extern "C" vp::Component *gv_new(vp::ComponentConf &config)
{
    return new DummyIp(config);
}
