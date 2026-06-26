#include "um_pwm.h"
#include <stdio.h>
#include "um_gpio.h"
#include "um_sys.h"
#include "um_os.h"
#include "um_log.h"

#define PWM_PIN UM_GPIO_NUM_44

int um_pwm_demo_main(void)
{
    int ret;
    um_pwm_cfg_t pwm_cfg;
    um_gpio_cfg_t cfg = {
        .mode = UM_GPIO_MODE_ALTERNATE_1, 
        .direction = UM_GPIO_DIRECTION_OUTPUT,
        .pull = UM_GPIO_PULL_NONE
    };

    um_gpio_init(PWM_PIN, &cfg);

    // 1. 初始化PWM通道0
    ret = um_pwm_init(UM_PWM_0);
    if (ret != 0) {
        UM_LOG_DEBUG("PWM init failed: %d\n", ret);
        return -1;
    }

    // 2. 配置PWM参数（1组，周期20ms，占空比10ms）
    pwm_cfg.cfg_num = 1;
    pwm_cfg.period_type[0] = UM_PWM_PERIOD_TYPE_US;
    pwm_cfg.period[0] = 20000; // 20ms
    pwm_cfg.duty[0] = 20;      // 20%占空比

    ret = um_pwm_set_cfg(UM_PWM_0, pwm_cfg);
    if (ret != 0) {
        UM_LOG_DEBUG("PWM set config failed: %d\n", ret);
        return -1;
    }

    // 3. 启动PWM输出（永久循环）
    ret = um_pwm_start(UM_PWM_0, 0);
    if (ret != 0) {
        UM_LOG_DEBUG("PWM start failed: %d\n", ret);
        return -1;
    }
    UM_LOG_DEBUG("PWM started.\n");

    // 4. 获取当前PWM配置
    um_pwm_cfg_t get_cfg;
    ret = um_pwm_get_cfg(UM_PWM_0, &get_cfg);
    if (ret == 0) {
        UM_LOG_DEBUG("Current PWM config: group=%d, period=%u us, duty=%u us\n",
            get_cfg.cfg_num, get_cfg.period[0], get_cfg.duty[0]);
    }
    osDelay(2000);
    // 5. 停止PWM输出
    ret = um_pwm_stop(UM_PWM_0);
    if (ret != 0) {
        UM_LOG_DEBUG("PWM stop failed: %d\n", ret);
        return -1;
    }
    UM_LOG_DEBUG("PWM stopped.\n");

    // 6. 去初始化PWM通道
    ret = um_pwm_deinit(UM_PWM_0);
    if (ret != 0) {
        UM_LOG_DEBUG("PWM deinit failed: %d\n", ret);
        return -1;
    }
    UM_LOG_DEBUG("PWM deinitialized.\n");

    return 0;
}

