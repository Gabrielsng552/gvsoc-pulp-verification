import gvsoc.systree
from ips.custom.dummy_ip.dummy_ip import DummyIp
from ips.custom.dummy_ip.test_master import TestMaster
from vp.clock_domain import Clock_domain

class DummyIpTestbench(gvsoc.systree.Component):
    def __init__(self, parent, name):
        super().__init__(parent, name)

        clock = Clock_domain(self, 'clock', frequency=50000000)
        test_master = TestMaster(self, 'test_master')
        dummy_ip = DummyIp(self, 'dummy_ip')

        # Gunakan self.bind standar
        self.bind(clock, 'out', test_master, 'clock')
        self.bind(clock, 'out', dummy_ip, 'clock')

        # Sambungan data
        self.bind(test_master, 'out', dummy_ip, 'input')
