#define DT_DRV_COMPAT zmk_behavior_divled

#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/logging/log.h>
#include <drivers/behavior.h>

LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

#include <zmk/behavior.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

#define LED0_NODE DT_ALIAS(led0)
static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(LED0_NODE, gpios);

struct behavior_divled_config {
    struct gpio_dt_spec gpio;
};

// Initialization Function (Optional)
static int divled_init(const struct device *dev) {
    LOG_INF("Divled init");
    return 0;
};

static int on_divled_binding_pressed(
    struct zmk_behavior_binding *binding,
    struct zmk_behavior_binding_event event
) {
    const struct device *dev = zmk_behavior_get_binding(binding->behavior_dev);
    // const struct behavior_divled_config *config = dev->config;
    
    gpio_pin_set_dt(&, 1);
    LOG_INF("Divled binding pressed");
    return ZMK_BEHAVIOR_OPAQUE;
};

static int on_divled_binding_released(
    struct zmk_behavior_binding *binding,
    struct zmk_behavior_binding_event event
) {
    const struct device *dev = zmk_behavior_get_binding(binding->behavior_dev);
    // const struct behavior_divled_config *config = dev->config;
    // gpio_pin_set_dt(&config->gpio, 0);
    LOG_INF("Divled binding released");
    return ZMK_BEHAVIOR_OPAQUE;
};
    
// API struct
static const struct behavior_driver_api divled_driver_api = {
    .binding_pressed = on_divled_binding_pressed,
    .binding_released = on_divled_binding_released,
};

BEHAVIOR_DT_INST_DEFINE(
    0,                                   // Instance Number (0)
    divled_init,                         // Initialization Function
    NULL,                                // Power Management Device Pointer
    NULL,                        // Behavior Data Pointer
    NULL,                        // Behavior Configuration Pointer
    POST_KERNEL,                         // Initialization Level
    CONFIG_KERNEL_INIT_PRIORITY_DEFAULT, // Device Priority
    &divled_driver_api                   // API struct
);                  
    
#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */