/*
 * Keep the OLED panel off after boot: once the display is initialized, power it off.
 * The user turns it back on with &ol_pwr ZMK_OLED_POWER_TOGGLE (zmk-oled-brightness).
 */

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/init.h>
#include <zephyr/kernel.h>

#include <zmk/display.h>
#include <zmk/oled_brightness.h>

#include <dt-bindings/zmk-oled-brightness/oled-brightness.h>

#if DT_HAS_CHOSEN(zephyr_display) && IS_ENABLED(CONFIG_ZMK_OLED_BRIGHTNESS)

static void boot_off_work(struct k_work *work);

static K_WORK_DELAYABLE_DEFINE(boot_off, boot_off_work);

static void boot_off_work(struct k_work *work) {
    if (!zmk_display_is_initialized()) {
        k_work_reschedule(&boot_off, K_MSEC(100));
        return;
    }

    zmk_oled_power_set(ZMK_OLED_POWER_OFF);
}

static int boot_off_init(void) {
    k_work_schedule(&boot_off, K_MSEC(500));
    return 0;
}

SYS_INIT(boot_off_init, APPLICATION, CONFIG_APPLICATION_INIT_PRIORITY);

#endif
