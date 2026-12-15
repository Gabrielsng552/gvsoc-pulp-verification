import gvsoc.systree

class DummyIpRtl(gvsoc.systree.Component):
    def __init__(self, parent, name):
        super().__init__(parent, name)

        # Daftarkan wrapper, file C++ hasil Verilator, dan runtime Verilator
        self.add_sources([
            'ips/custom/dummy_ip_rtl/dummy_ip_rtl.cpp',
            'ips/custom/dummy_ip_rtl/obj_dir/Vdummy_ip.cpp',
            'ips/custom/dummy_ip_rtl/obj_dir/Vdummy_ip__Syms.cpp',
            'ips/custom/dummy_ip_rtl/obj_dir/Vdummy_ip___024root__DepSet_h3f22f5e9__0.cpp',
            'ips/custom/dummy_ip_rtl/obj_dir/Vdummy_ip___024root__DepSet_h3f22f5e9__0__Slow.cpp',
            'ips/custom/dummy_ip_rtl/obj_dir/Vdummy_ip___024root__DepSet_hdf595a19__0.cpp',
            'ips/custom/dummy_ip_rtl/obj_dir/Vdummy_ip___024root__DepSet_hdf595a19__0__Slow.cpp',
            'ips/custom/dummy_ip_rtl/obj_dir/Vdummy_ip___024root__Slow.cpp',
            '/usr/share/verilator/include/verilated.cpp',
            '/usr/share/verilator/include/verilated_threads.cpp',
        ])

        # Daftarkan direktori header Verilator
        self.add_c_flags([
            '-I/home/gabriel/Documents/GVSOC/pulp/models/ips/custom/dummy_ip_rtl/obj_dir',
            '-I/usr/share/verilator/include',
            '-I/usr/share/verilator/include/vltstd',
        ])

    # Port slave APB untuk disambungkan ke crossbar SoC
    def i_INPUT(self):
        return gvsoc.systree.SlaveItf(self, 'input')
