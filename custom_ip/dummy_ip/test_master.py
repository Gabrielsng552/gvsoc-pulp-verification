import gvsoc.systree  # Modul inti GVSoC untuk membangun hierarki komponen (System Tree)


# 1. DEKLARASI CLASS WRAPPER KOMPONEN MASTER
# Inherit dari gvsoc.systree.Component agar model C++ TestMaster dapat direpresentasikan
# sebagai node aktif di dalam konfigurasi arsitektur Python GVSoC.
class TestMaster(gvsoc.systree.Component):

    # 2. KONSTRUKTOR & PENDAFTARAN SOURCE CODE C++
    def __init__(self, parent, name):
        # Memanggil konstruktor superclass untuk mendaftarkan instance ini ke parent node
        super().__init__(parent, name)

        # Mendaftarkan path file C++ ke build system (Makefile) GVSoC.
        # File ini akan dikompilasi menjadi shared library (.so) saat perintah 'make build' dijalankan.
        self.add_sources([
            'ips/custom/dummy_ip/test_master.cpp',
        ])

    # 3. DEKLARASI ANTARMUKA PORT OUTPUT / MASTER
    # Metode berawalan 'o_' adalah konvensi GVSoC untuk mendefinisikan port output/master.
    # Menerima argumen 'itf' (objek interface tujuan) lalu mengikatkannya ke identifier string 'out',
    # yang harus sama persis dengan nama port di new_master_port("out", &out) pada test_master.cpp.
    def o_OUT(self, itf):
        self.itf_bind('out', itf)

    # 4. DEKLARASI ANTARMUKA PORT INPUT CLOCK
    # Metode berawalan 'i_' adalah konvensi GVSoC untuk port input/slave.
    # Mengekspos port 'clock' bawaan dari base class Component sebagai SlaveItf
    # agar objek Clock_domain di testbench dapat terhubung ke komponen ini.
    def i_CLOCK(self):
        return gvsoc.systree.SlaveItf(self, 'clock')
