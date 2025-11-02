// LMX2581 uWire bit-bang driver (Zephyr)
// Pins are provided by devicetree (app.overlay)

#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/sys/printk.h>
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <stdint.h>
#include "lmx2581.h"


static const struct gpio_dt_spec LMX_DATA = GPIO_DT_SPEC_GET(DT_ALIAS(lmx_data), gpios);
static const struct gpio_dt_spec LMX_CE   = GPIO_DT_SPEC_GET(DT_ALIAS(lmx_ce),   gpios);
static const struct gpio_dt_spec LMX_LE   = GPIO_DT_SPEC_GET(DT_ALIAS(lmx_le),   gpios);
static const struct gpio_dt_spec LMX_CLK  = GPIO_DT_SPEC_GET(DT_ALIAS(lmx_clk),  gpios);
static const struct gpio_dt_spec LMX_BUSY = GPIO_DT_SPEC_GET(DT_ALIAS(lmx_busy), gpios);

// static const struct gpio_dt_spec LMX_DATA = GPIO_DT_SPEC_GET(DT_PATH(zephyr_user), data_gpios);
// static const struct gpio_dt_spec LMX_CE   = GPIO_DT_SPEC_GET(DT_PATH(zephyr_user), ce_gpios);
// static const struct gpio_dt_spec LMX_LE   = GPIO_DT_SPEC_GET(DT_PATH(zephyr_user), le_gpios);
// static const struct gpio_dt_spec LMX_CLK  = GPIO_DT_SPEC_GET(DT_PATH(zephyr_user), clk_gpios);
// static const struct gpio_dt_spec LMX_BUSY = GPIO_DT_SPEC_GET(DT_PATH(zephyr_user), busy_gpios);


#ifndef UWIRE_DELAY_US
#define UWIRE_DELAY_US 1
#endif

static inline void uwire_delay(void)
{
    k_busy_wait(UWIRE_DELAY_US);
}


static inline int pin_cfg_out_low(const struct gpio_dt_spec *spec)
{
    if (!device_is_ready(spec->port)) {
        return -ENODEV;
    }
    return gpio_pin_configure_dt(spec, GPIO_OUTPUT);
}

int lmx2581_init(void)
{
    printk("LMX: init start\n");
    if (!gpio_is_ready_dt(&LMX_DATA)){
        printk("LMX: DATA port not ready\n");
        return -1;
    }
    if (!gpio_is_ready_dt(&LMX_CLK)){
        printk("LMX: CLK port not ready\n");
        return -1;
    }
    if (!gpio_is_ready_dt(&LMX_LE)){
        printk("LMX: LE port not ready\n");
        return -1;
    }
    if (!gpio_is_ready_dt(&LMX_CE)){
        printk("LMX: CE port not ready\n");
        return -1;
    }
    int ret = 0;
    ret = gpio_pin_configure_dt(&LMX_DATA, GPIO_OUTPUT_LOW);
    if (ret < 0)
    {
        printk("LMX: DATA cfg failed (%d)\n", ret);
        return -1;
    }
    ret = gpio_pin_configure_dt(&LMX_CLK, GPIO_OUTPUT_LOW);
    if (ret < 0)
    {
        printk("LMX: CLK cfg failed (%d)\n", ret);
        return -1;
    }
    ret = gpio_pin_configure_dt(&LMX_LE, GPIO_OUTPUT_LOW);
    if (ret < 0)
    {
        printk("LMX: LE cfg failed (%d)\n", ret);
        return -1;
    }
    ret = gpio_pin_configure_dt(&LMX_CE, GPIO_OUTPUT_LOW);
    if (ret < 0)
    {
        printk("LMX: CE cfg failed (%d)\n", ret);
        return -1;
    }


    // CE high to enable the device
    gpio_pin_set_dt(&LMX_CE, 1);
    lmx2581_gpio_test();
    uwire_delay();
    printk("LMX: init done\n");
    return 0;
}

void lmx2581_program_begin(void)
{
    gpio_pin_set_dt(&LMX_BUSY, 1);
    printk("LMX: BUSY=1 (begin)\n");
}

void lmx2581_program_end(void)
{
    gpio_pin_set_dt(&LMX_BUSY, 0);
    printk("LMX: BUSY=0 (end)\n");
}

void lmx2581_gpio_test(void)
{
    printk("LMX: gpio_test pulse 10x\n");
    for (int i = 0; i < 10; ++i) {
        gpio_pin_set_dt(&LMX_LE, 1);
        k_busy_wait(10);
        gpio_pin_set_dt(&LMX_LE, 0);
        k_busy_wait(10);

        gpio_pin_set_dt(&LMX_CLK, 1);
        k_busy_wait(10);
        gpio_pin_set_dt(&LMX_CLK, 0);
        k_busy_wait(10);

        gpio_pin_set_dt(&LMX_CE, 1);
        k_busy_wait(10);
        gpio_pin_set_dt(&LMX_CE, 0);
        k_busy_wait(10);

        gpio_pin_set_dt(&LMX_DATA, 1);
        k_busy_wait(10);
        gpio_pin_set_dt(&LMX_DATA, 0);
        k_busy_wait(10);
    }
}


static void shift_msb_first(uint64_t value, unsigned int nbits)
{
    // Ensure LE low during shift
    gpio_pin_set_dt(&LMX_LE, 0);
    uwire_delay();

    for (int i = (int)nbits - 1; i >= 0; --i) {
        int bit = (int)((value >> i) & 0x1u);
        gpio_pin_set_dt(&LMX_DATA, bit);
        uwire_delay();
        // Rising edge clocks the bit in
        gpio_pin_set_dt(&LMX_CLK, 1);
        uwire_delay();
        gpio_pin_set_dt(&LMX_CLK, 0);
    }
}

static void le_latch(void)
{
    uwire_delay();
    gpio_pin_set_dt(&LMX_LE, 1);
    uwire_delay();
    gpio_pin_set_dt(&LMX_LE, 0);
    uwire_delay();
}

void lmx2581_write32(uint32_t word)
{
    printk("LMX: write32 0x%08x\n", word);
    shift_msb_first((uint64_t)word, 32u);
    le_latch();
}
