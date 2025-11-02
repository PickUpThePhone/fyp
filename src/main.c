#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include "lmx2581.h" // temporarily disabled while pins are set to hi-Z
int main(void)
{
        int ret = lmx2581_init();
        if (ret < 0)
        {
                return -1;
        }

        // // Program the provided register set once at boot.
        // // Values below are full 32-bit frames with address in the 4 LSBs.
        // lmx2581_program_begin();
        // // Datasheet 8.5.2: First, program R5 with RESET (R5[4]) = 1 (self-clearing)
        // // Data field has only bit 4 set -> 0x00000010; address nibble = 0x5
        // lmx2581_write32(0x00000105u); // R5 RESET=1
        // lmx2581_write32(0x021FE80Fu); // R15
        // lmx2581_write32(0x4082C10Du); // R13
        // lmx2581_write32(0x210050CAu); // R10
        // lmx2581_write32(0x03C7C039u); // R9
        // lmx2581_write32(0x207DDBF8u); // R8
        // lmx2581_write32(0x00082317u); // R7
        // lmx2581_write32(0x000004C6u); // R6
        // lmx2581_write32(0x00308005u); // R5
        // lmx2581_write32(0x00000004u); // R4
        // lmx2581_write32(0x2004F3E3u); // R3 (updated)
        // lmx2581_write32(0x0FD09002u); // R2
        // lmx2581_write32(0xC4002051u); // R1 (updated)
        // lmx2581_write32(0x40870000u); // R0 (updated)
        // k_msleep(20);
        // lmx2581_write32(0x40870000u); // R0 again (per datasheet recommendation)
        // lmx2581_program_end();

        while (1) {
                lmx2581_program_begin();
                k_sleep(K_MSEC(1000));
                lmx2581_program_end();
                k_sleep(K_MSEC(1000));
        }
}
int main(void)
{
        // Hardcode P1.00..P1.03 as high-impedance inputs (LMX uWire lines)
        const struct device *gpio1 = DEVICE_DT_GET(DT_NODELABEL(gpio1));
        if (!device_is_ready(gpio1)) {
                printk("gpio1 not ready\n");
                return -ENODEV;
        }

        // DATA=P1.00, CE=P1.01, LE=P1.02, CLK=P1.03 -> inputs, no pulls
        gpio_pin_configure(gpio1, 0, GPIO_INPUT);
        gpio_pin_configure(gpio1, 1, GPIO_INPUT);
        gpio_pin_configure(gpio1, 2, GPIO_INPUT);
        gpio_pin_configure(gpio1, 3, GPIO_INPUT);

        // Previous programming sequence temporarily disabled
        // lmx2581_init();
        // lmx2581_program_begin();
        // lmx2581_write32(...);
        // lmx2581_program_end();

        while (1) {
                k_sleep(K_MSEC(1000));
        }
        return 0;
}
