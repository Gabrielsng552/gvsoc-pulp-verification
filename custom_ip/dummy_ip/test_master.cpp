#include <vp/vp.hpp>
#include <vp/itf/io.hpp>
#include <cstdint>

// 1. DEKLARASI KELAS KOMPONEN
// Inherit dari kelas vp::Component agar GVSoC engine mengenali objek ini sebagai model simulasi yang valid.
class TestMaster : public vp::Component {
public:
    TestMaster(vp::ComponentConf &config);
    void reset(bool active);

private:
    // Instansiasi port I/O berjenis Master untuk mengirim request I/O keluar (TX)
    vp::IoMaster out;
    
    // Instansiasi struktur paket I/O request bawaan GVSoC (berisi header, address, data, mode)
    vp::IoReq req;
};

// 2. KONSTRUKTOR / INSTANSIASI
TestMaster::TestMaster(vp::ComponentConf &config) : vp::Component(config) {
    // Mendaftarkan objek port "out" ke sistem routing GVSoC menggunakan identifier string "out".
    // Identifier string ini dibutuhkan oleh Python API untuk proses interface binding di top-level.
    new_master_port("out", &out);
}

// 3. CALLBACK EXECUTION (STATE MACHINE)
void TestMaster::reset(bool active) {
    // Sistem GVSoC memanggil fungsi reset(True) saat inisiasi, lalu reset(False) saat runtime dimulai.
    // Blok logika ini dieksekusi tepat setelah fase reset selesai (active == false).
    if (!active) {
        this->get_trace()->msg(vp::Trace::LEVEL_INFO, "Memulai pengujian Dummy IP...\n");

        // --- FASE 1: WRITE REQUEST ---
        uint32_t write_data = 0x12345678;        // Alokasi memori lokal untuk payload data

        req.init();                              // Reset dan bersihkan header/parameter dari objek paket IoReq
        req.set_addr(0x0);                       // Set target memory offset ke 0x0
        req.set_size(sizeof(uint32_t));          // Definisikan lebar bandwidth transaksi ke 32-bit (4 bytes)
        req.set_is_write(true);                  // Set mode transaksi ke boolean True (Write operation)
        
        // Casting address memory lokal menggunakan uint8_t pointer agar format array byte dapat diterima oleh API.
        req.set_data(reinterpret_cast<uint8_t*>(&write_data)); 

        // Eksekusi pemanggilan fungsi req() untuk mengirim paket melalui port master
        vp::IoReqStatus status = out.req(&req);  
        
        if (status == vp::IO_REQ_OK) {
            this->get_trace()->msg(vp::Trace::LEVEL_INFO, "Tulis berhasil: 0x%x\n", write_data);
        }

        // --- FASE 2: READ REQUEST (LOOPBACK) ---
        uint32_t read_data = 0;                  // Alokasi buffer kosong untuk menampung return value dari slave

        req.set_is_write(false);                 // Ubah mode transaksi header menjadi boolean False (Read operation)
        
        // Passing address buffer lokal kita ke dalam payload paket agar direferensikan (ditulis) oleh slave
        req.set_data(reinterpret_cast<uint8_t*>(&read_data)); 

        // Eksekusi ulang pemanggilan fungsi req()
        status = out.req(&req);                  
        
        // --- FASE 3: DATA VALIDATION ---
        if (status == vp::IO_REQ_OK) {
            // Membandingkan nilai return value di buffer dengan initial value secara langsung
            if (read_data == 0x12345678) {
                this->get_trace()->msg(vp::Trace::LEVEL_INFO, "PENGUJIAN SUKSES! Loopback data terbaca: 0x%x\n", read_data);
            } else {
                this->get_trace()->msg(vp::Trace::LEVEL_ERROR, "GAGAL: Data tidak sesuai (0x%x)\n", read_data);
            }
        }
    }
}

// 4. COMPONENT EXPORTER / ENTRY POINT
// Menggunakan deklarasi extern "C" untuk mencegah C++ name mangling saat proses kompilasi gcc.
// Ini diperlukan agar engine core GVSoC bisa melacak dan memuat shared library (.so) secara dinamis menggunakan pointer gv_new.
extern "C" vp::Component *gv_new(vp::ComponentConf &config) {
    return new TestMaster(config);
}
