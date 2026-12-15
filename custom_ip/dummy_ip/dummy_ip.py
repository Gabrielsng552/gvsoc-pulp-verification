import gvsoc.systree  # Modul inti GVSoC untuk membangun hierarki komponen (System Tree)


# 1. DEKLARASI CLASS WRAPPER KOMPONEN
# Inherit dari gvsoc.systree.Component agar model C++ dapat direpresentasikan
# sebagai node yang valid di dalam konfigurasi arsitektur Python GVSoC.
class DummyIp(gvsoc.systree.Component):

    # 2. KONSTRUKTOR & PENDAFTARAN SOURCE CODE C++
    def __init__(self, parent, name):
        # Memanggil konstruktor superclass untuk mendaftarkan instance ini ke parent node
        super().__init__(parent, name)

        # Mendaftarkan path file C++ ke build system (Makefile) GVSoC.
        # File ini akan dikompilasi menjadi shared library (.so) saat perintah 'make build' dijalankan.
        self.add_sources([
            'ips/custom/dummy_ip/dummy_ip.cpp',
        ])

    # 3. DEKLARASI ANTARMUKA PORT (INTERFACE)
    # Metode berawalan 'i_' adalah konvensi GVSoC untuk mendefinisikan port input/slave.
    # Mengembalikan objek SlaveItf dengan identifier string 'input' yang harus sama persis
    # dengan nama port yang didaftarkan melalui new_slave_port("input", ...) di dummy_ip.cpp.
    def i_INPUT(self):
        return gvsoc.systree.SlaveItf(self, 'input')
