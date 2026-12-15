#include <stdint.h>

// Base address periferal pada peta memori pulp-open (soc.json)
#define DUMMY_IP_BASE   0x1A120000
#define STDOUT_BASE     0x1A10F000
#define UDMA_BASE       0x1A102000

// Register global UDMA (Clock Gating)
#define UDMA_CONF_CG    (*(volatile uint32_t *)(UDMA_BASE + 0x00))

// Kanal UDMA SPIM0 (Periph ID = 1 -> offset 0x100 dari UDMA_BASE)
#define SPIM0_BASE      (UDMA_BASE + 0x100)
#define SPIM0_RX_SADDR  (*(volatile uint32_t *)(SPIM0_BASE + 0x00))
#define SPIM0_RX_SIZE   (*(volatile uint32_t *)(SPIM0_BASE + 0x04))
#define SPIM0_RX_CFG    (*(volatile uint32_t *)(SPIM0_BASE + 0x08))

#define SPIM0_TX_SADDR  (*(volatile uint32_t *)(SPIM0_BASE + 0x10))
#define SPIM0_TX_SIZE   (*(volatile uint32_t *)(SPIM0_BASE + 0x14))
#define SPIM0_TX_CFG    (*(volatile uint32_t *)(SPIM0_BASE + 0x18))

#define SPIM0_CMD_SADDR (*(volatile uint32_t *)(SPIM0_BASE + 0x20))
#define SPIM0_CMD_SIZE  (*(volatile uint32_t *)(SPIM0_BASE + 0x24))
#define SPIM0_CMD_CFG   (*(volatile uint32_t *)(SPIM0_BASE + 0x28))

// Bit konfigurasi kanal UDMA: EN (bit 4) | SIZE_32 (2 << 1 = 4) -> 0x14
#define UDMA_CFG_EN_32BIT 0x14

// Encoding perintah SPIM v3 (udma_spim_v3.h)
#define SPI_CMD_CFG(div, cpol, cpha) \
    ((0U << 28) | ((cpol) << 9) | ((cpha) << 8) | ((div) & 0xFF))
#define SPI_CMD_SOT(cs) \
    ((1U << 28) | ((cs) & 0x3))
#define SPI_CMD_SEND_CMD(cmd, bits, qpi) \
    ((2U << 28) | ((qpi) << 27) | (((bits) - 1) << 16) | ((cmd) & 0xFFFF))
#define SPI_CMD_SEND_BITS(data, bits, qpi) \
    ((2U << 28) | ((qpi) << 27) | (((bits) - 1) << 16) | ((data) & 0xFFFF))
#define SPI_CMD_TX_DATA(words, wordstrans, bitsword, qpi, lsbfirst) \
    ((6U << 28) | ((qpi) << 27) | ((lsbfirst) << 26) | ((wordstrans) << 21) | \
     (((bitsword) - 1) << 16) | (((words) - 1) & 0xFFFF))
#define SPI_CMD_RX_DATA(words, wordstrans, bitsword, qpi, lsbfirst) \
    ((7U << 28) | ((qpi) << 27) | ((lsbfirst) << 26) | ((wordstrans) << 21) | \
     (((bitsword) - 1) << 16) | (((words) - 1) & 0xFFFF))
#define SPI_CMD_EOT(evt, cs_keep) \
    ((9U << 28) | ((cs_keep) << 1) | ((evt) & 0x1))

void print_str(const char *s) {
    volatile uint32_t *stdout_reg = (volatile uint32_t *)STDOUT_BASE;
    while (*s) {
        *stdout_reg = (uint32_t)(*s++);
    }
}

void print_hex(uint32_t val) {
    const char hex[] = "0123456789ABCDEF";
    char buf[11];
    buf[0] = '0';
    buf[1] = 'x';
    for (int i = 0; i < 8; i++) {
        buf[2 + i] = hex[(val >> ((7 - i) * 4)) & 0xF];
    }
    buf[10] = '\0';
    print_str(buf);
}

// Buffer DMA di L2 RAM (0x1C00xxxx)
static volatile uint32_t spi_cmd_tx_buf[6] __attribute__((aligned(4)));
static volatile uint32_t spi_cmd_rx_buf[6] __attribute__((aligned(4)));
static volatile uint32_t spi_tx_data[2]    __attribute__((aligned(4)));
static volatile uint32_t spi_rx_data[2]    __attribute__((aligned(4)));

void run_tests(void) {
    // ------------------------------------------------------------------
    // PENGUJIAN 1: Custom IP RTL (APB Slave @ 0x1A120000)
    // ------------------------------------------------------------------
    volatile uint32_t *dummy_reg = (volatile uint32_t *)(DUMMY_IP_BASE + 0x0);
    print_str("[1/2] Menguji Custom IP RTL (0x1A120000)...\n");
    *dummy_reg = 0x12345678;
    uint32_t hasil_ip = *dummy_reg;

    if (hasil_ip == 0x12345678) {
        print_str("  -> SUKSES Custom IP: terbaca ");
        print_hex(hasil_ip);
        print_str("\n");
    } else {
        print_str("  -> GAGAL Custom IP!\n");
    }

    // ------------------------------------------------------------------
    // PENGUJIAN 2: UDMA SPIM0 -> External SPI Flash (Atxp032)
    //   2A. Page Program (CMD 0x02) menulis 0xCAFEBABE ke alamat 0x000100
    //   2B. IO Read      (CMD 0x03) membaca kembali dari alamat 0x000100
    // ------------------------------------------------------------------
    print_str("[2/2] Menguji UDMA SPIM0 -> SPI Flash (Write 0x02 & Read 0x03)...\n");

    // Aktifkan clock gating untuk UDMA Periph ID 1 (SPIM0)
    UDMA_CONF_CG = (1U << 1);

    // --- 2A. Tulis 0xCAFEBABE ke alamat Flash 0x000100 ---
    spi_tx_data[0] = 0xCAFEBABE;

    spi_cmd_tx_buf[0] = SPI_CMD_CFG(2, 0, 0);
    spi_cmd_tx_buf[1] = SPI_CMD_SOT(0);
    spi_cmd_tx_buf[2] = SPI_CMD_SEND_CMD(0x02, 8, 0);     // CMD_PP (Page Program)
    spi_cmd_tx_buf[3] = SPI_CMD_SEND_BITS(0x0001, 16, 0); // Alamat 16-bit atas: 0x0001
    spi_cmd_tx_buf[4] = SPI_CMD_SEND_BITS(0x00, 8, 0);    // Alamat 8-bit bawah: 0x00 -> total 0x000100
    spi_cmd_tx_buf[5] = SPI_CMD_TX_DATA(1, 0, 32, 0, 0);  // Kirim 1 word (32-bit)

    SPIM0_TX_SADDR  = (uint32_t)(uintptr_t)&spi_tx_data[0];
    SPIM0_TX_SIZE   = 4;
    SPIM0_TX_CFG    = UDMA_CFG_EN_32BIT;

    SPIM0_CMD_SADDR = (uint32_t)(uintptr_t)&spi_cmd_tx_buf[0];
    SPIM0_CMD_SIZE  = 24;
    SPIM0_CMD_CFG   = UDMA_CFG_EN_32BIT;

    // Tunggu transfer TX selesai lalu kirim EOT untuk melepas CS0
    for (volatile int d = 0; d < 3000; d++);
    spi_cmd_tx_buf[0] = SPI_CMD_EOT(1, 0);
    SPIM0_CMD_SADDR = (uint32_t)(uintptr_t)&spi_cmd_tx_buf[0];
    SPIM0_CMD_SIZE  = 4;
    SPIM0_CMD_CFG   = UDMA_CFG_EN_32BIT;
    for (volatile int d = 0; d < 1500; d++);

    // --- 2B. Baca kembali 4 byte dari alamat Flash 0x000100 ---
    spi_rx_data[0] = 0x00000000;

    spi_cmd_rx_buf[0] = SPI_CMD_CFG(2, 0, 0);
    spi_cmd_rx_buf[1] = SPI_CMD_SOT(0);
    spi_cmd_rx_buf[2] = SPI_CMD_SEND_CMD(0x03, 8, 0);     // CMD_READ_SIMPLE (IO Read)
    spi_cmd_rx_buf[3] = SPI_CMD_SEND_BITS(0x0001, 16, 0); // Alamat 16-bit atas: 0x0001
    spi_cmd_rx_buf[4] = SPI_CMD_SEND_BITS(0x00, 8, 0);    // Alamat 8-bit bawah: 0x00 -> total 0x000100
    spi_cmd_rx_buf[5] = SPI_CMD_RX_DATA(1, 0, 32, 0, 0);  // Baca 1 word (32-bit)

    SPIM0_RX_SADDR  = (uint32_t)(uintptr_t)&spi_rx_data[0];
    SPIM0_RX_SIZE   = 4;
    SPIM0_RX_CFG    = UDMA_CFG_EN_32BIT;

    SPIM0_CMD_SADDR = (uint32_t)(uintptr_t)&spi_cmd_rx_buf[0];
    SPIM0_CMD_SIZE  = 24;
    SPIM0_CMD_CFG   = UDMA_CFG_EN_32BIT;

    for (volatile int timeout = 0; timeout < 10000; timeout++) {
        if (spi_rx_data[0] != 0x00000000) {
            break;
        }
    }

    spi_cmd_rx_buf[0] = SPI_CMD_EOT(1, 0);
    SPIM0_CMD_SADDR = (uint32_t)(uintptr_t)&spi_cmd_rx_buf[0];
    SPIM0_CMD_SIZE  = 4;
    SPIM0_CMD_CFG   = UDMA_CFG_EN_32BIT;

    uint32_t flash_val = spi_rx_data[0];
    print_str("  -> Data tertulis ke SPI Flash : 0xCAFEBABE\n");
    print_str("  -> Data terbaca dari SPI Flash: ");
    print_hex(flash_val);
    print_str("\n");

    if (flash_val == 0xCAFEBABE) {
        print_str("  -> SUKSES SPI Flash Write & Read terverifikasi!\n");
    } else {
        print_str("  -> PERINGATAN: Data SPI Flash belum cocok.\n");
    }

    // Beri sinyal End-of-Computation (EOC) ke GVSoC agar simulasi berhenti bersih (exit 0)
    *(volatile uint32_t *)0x1A1040A0 = (1U << 31) | 0;
    while (1);
}

void __attribute__((naked)) _start(void) {
    __asm__ volatile (
        "li sp, 0x1C080000\n"
        "j run_tests\n"
    );
}
