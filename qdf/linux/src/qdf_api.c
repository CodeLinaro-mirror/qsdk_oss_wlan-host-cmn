/*
 * Copyright (c) 2020 The Linux Foundation. All rights reserved.
 *
 * Permission to use, copy, modify, and/or distribute this software for
 * any purpose with or without fee is hereby granted, provided that the
 * above copyright notice and this permission notice appear in all
 * copies.
 *
 * THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL
 * WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE
 * AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL
 * DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR
 * PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER
 * TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR
 * PERFORMANCE OF THIS SOFTWARE.
 */

/**
 * DOC: qdf_api.c
 * This file provides OS abstraction API's.
 */

#include <linux/kernel.h>
#include <linux/version.h>
#include <linux/module.h>
#include <linux/workqueue.h>
#include "qdf_module.h"
#include "qdf_defer.h"
#include "qdf_hrtimer.h"
#include "qdf_time.h"
#include "qdf_nbuf.h"
#include "qdf_mem.h"

/**
 * qdf_flush_work - Flush a deferred task on non-interrupt context
 * @hdl: OS handle
 * @work: pointer to work
 * Return: none
 */
void qdf_flush_work(qdf_handle_t hdl, qdf_work_t *work)
{
	__qdf_flush_work(hdl, work);
}
qdf_export_symbol(qdf_flush_work);

/**
 * qdf_hrtimer_get_remaining() - check remaining time in
 * the one of the queue.
 * @timer: pointer to the qdf_hrtimer_data_t object
 * Return: remaining time as qdf_ktime_t object
 */
qdf_ktime_t qdf_hrtimer_get_remaining(qdf_hrtimer_data_t *timer)
{
	return __qdf_hrtimer_get_remaining(timer);
}
qdf_export_symbol(qdf_hrtimer_get_remaining);

/**
 * qdf_hrtimer_start() - Starts hrtimer in given context
 * @timer: pointer to the qdf_hrtimer_data_t object
 * @interval: interval to forward as qdf_ktime_t object
 * @mode: mode of qdf_hrtimer_data_t
 * Return: void
 */
void qdf_hrtimer_start(qdf_hrtimer_data_t *timer, qdf_ktime_t interval,
                       enum qdf_hrtimer_mode mode)
{
        __qdf_hrtimer_start(timer, interval, mode);
}
qdf_export_symbol(qdf_hrtimer_start);

/**
 * qdf_ktime_get - Gets the current time as qdf_ktime_t object
 * Return: current time as qdf_ktime_t object
 */
qdf_ktime_t qdf_ktime_get(void)
{
        return __qdf_ktime_get();
}
qdf_export_symbol(qdf_ktime_get);

/**
 * qdf_hrtimer_cancel() - Cancels hrtimer in given context
 * @timer: pointer to the qdf_hrtimer_data_t object
 * Return: void
 */
void qdf_hrtimer_cancel(qdf_hrtimer_data_t *timer)
{
        __qdf_hrtimer_cancel(timer);
}
qdf_export_symbol(qdf_hrtimer_cancel);

/**
 * qdf_hrtimer_kill() - kills hrtimer in given context
 * @timer: pointer to the hrtimer object
 * Return: void
 */
void qdf_hrtimer_kill(__qdf_hrtimer_data_t *timer)
{
         __qdf_hrtimer_kill(timer);
}
qdf_export_symbol(qdf_hrtimer_kill);

/**
 * qdf_hrtimer_forward() - forward the hrtimer
 * @timer: pointer to the qdf_hrtimer_data_t object
 * @now: current time as qdf_ktime_t object
 * @interval: interval to forward as qdf_ktime_t object
 * Return: the number of overruns
 */
uint64_t qdf_hrtimer_forward(qdf_hrtimer_data_t *timer,
                                           qdf_ktime_t now,
                                           qdf_ktime_t interval)
{
        return __qdf_hrtimer_forward(timer, now, interval);
}
qdf_export_symbol(qdf_hrtimer_forward);

/**
 * qdf_hrtimer_active() - check if timer is active
 * @timer: pointer to the qdf_hrtimer_data_t object
 * Return: false if timer is not active
 *         true if timer is active
 */
bool qdf_hrtimer_active(qdf_hrtimer_data_t *timer)
{
        return __qdf_hrtimer_active(timer);
}
qdf_export_symbol(qdf_hrtimer_active);

/**
 * qdf_hrtimer_init() - init hrtimer based on context
 * @timer: pointer to the qdf_hrtimer_data_t object
 * @callback: callback function to be fired
 * @qdf_clock_id: clock type
 * @qdf_hrtimer_mode: mode of qdf_hrtimer_data_t
 * @qdf_context_mode: interrupt context mode
 * Return: void
 */
void qdf_hrtimer_init(qdf_hrtimer_data_t *timer,
                                    qdf_hrtimer_func_t callback,
                                    enum qdf_clock_id clock,
                                    enum qdf_hrtimer_mode mode,
                                    enum qdf_context_mode ctx)
{
        __qdf_hrtimer_init(timer, callback, clock, mode, ctx);
}
qdf_export_symbol(qdf_hrtimer_init);

/**
 * qdf_cancel_work() - Cancel a work
 * @hdl: OS handle
 * @work: pointer to work
 * Return: true if work was pending, false otherwise
 */
bool qdf_cancel_work(qdf_handle_t hdl,
                                   qdf_work_t *work)
{
        return __qdf_cancel_work(hdl, work);
}
qdf_export_symbol(qdf_cancel_work);

/**
 * qdf_disable_work - disable the deferred task (synchronous)
 * @hdl: OS handle
 * @work: pointer to work
 * Return: unsigned int
 */
uint32_t qdf_disable_work(qdf_handle_t hdl, qdf_work_t *work)
{
        return __qdf_disable_work(hdl, work);
}
qdf_export_symbol(qdf_disable_work);

/**
 * qdf_destroy_work - destroy the deferred task (synchronous)
 * @hdl: OS handle
 * @work: pointer to work
 * Return: none
 */
void qdf_destroy_work(qdf_handle_t hdl, qdf_work_t *work)
{
        __qdf_disable_work(hdl, work);
}
qdf_export_symbol(qdf_destroy_work);

/**
 * qdf_destroy_workqueue - Destroy the workqueue
 * @hdl: OS handle
 * @wqueue: pointer to workqueue
 * Return: none
 */
void qdf_destroy_workqueue(qdf_handle_t hdl,qdf_workqueue_t *wqueue)
{
        __qdf_destroy_workqueue(hdl, wqueue);
}
qdf_export_symbol(qdf_destroy_workqueue);

/**
 * qdf_clk_prepare_enable - Enable and prepare the clock.
 * @clk_t: pointer to clk
 * Return: 0 for successful enable clock
 */
int qdf_clk_prepare_enable(struct clk *clk_t)
{
        return __qdf_clk_prepare_enable(clk_t);
}
qdf_export_symbol(qdf_clk_prepare_enable);

/**
 * qdf_clk_disable_unprepare - Disable and unprepare clock.
 * @clk_t: pointer to clk
 * Return: none
 */
void qdf_clk_disable_unprepare (struct clk *clk_t)
{
        __qdf_clk_disable_unprepare(clk_t);
}
qdf_export_symbol(qdf_clk_disable_unprepare);

/**
 * qdf_ktime_get_real - get the real (wall-) time in ktime_t format
 *
 * Return: ktime_t
 */
qdf_ktime_t qdf_ktime_get_real(void)
{
        return __qdf_ktime_get_real();
}
qdf_export_symbol(qdf_ktime_get_real);

/**
 * qdf_get_monotonic_boottime - get monotonic kernel boot time
 * This API is similar to qdf_get_system_boottime but it includes
 * time spent in suspend.
 *
 * Return: Time in microseconds
 */
uint64_t qdf_get_monotonic_boottime(void)
{
        return __qdf_get_monotonic_boottime();
}
qdf_export_symbol(qdf_get_monotonic_boottime);

/**
 * qdf_net_timestamp() - get the time stamp of the skb
 *@skb: sk buff
 *
 * Return: none
 */
void qdf_net_timestamp(struct sk_buff *skb)
{
        __qdf_net_timestamp(skb);
}
qdf_export_symbol(qdf_net_timestamp);

/**
 * qdf_net_timedelta - get the time delta
 *@t: current time
 *
 * Return: remaining time as ktime object
 */
ktime_t qdf_net_timedelta(ktime_t t)
{
        return __qdf_net_timedelta(t);
}
qdf_export_symbol(qdf_net_timedelta);

/**
 * qdf_create_workqueue - create a workqueue, This runs in non-interrupt
 * context, so can be preempted by H/W & S/W intr
 * @name: string
 * Return: pointer of type qdf_workqueue_t
 */
qdf_workqueue_t *qdf_create_workqueue(char *name)
{
        return  __qdf_create_workqueue(name);
}
qdf_export_symbol(qdf_create_workqueue);

/**
 * qdf_of_property_read_u32_array - Find and read an array of 32 bit integers
 * from a property.
 * @np :  device node from which the property value is to be read.
 * @propname: name of the property to be searched.
 * @out_values: pointer to return value, modified only if return value is 0
 * @sz: Size value.
 * Return: 0 returns the all bytes are copied success.
 */
int32_t qdf_of_property_read_u32_array(const struct device_node *np,
                                                     char *propname,
                                                     uint32_t *out_values,
                                                     qdf_size_t sz)
{
        return __qdf_of_property_read_u32_array(np, propname, out_values, sz);
}
qdf_export_symbol(qdf_of_property_read_u32_array);

/* qdf_of_property_read_u32 - Find and read an 32 bit integer
 * from a property.
 * @np :  device node from which the property value is to be read.
 * @propname: name of the property to be searched.
 * @out_values: pointer to return value, modified only if return value is 0
 * Return: 0 returns the all bytes are copied success.
 */
int32_t  qdf_of_property_read_u32(const struct device_node *np,
                                       const char *propname,
                                       uint32_t *out_value)
{
        return __qdf_of_property_read_u32(np, propname, out_value);
}
qdf_export_symbol(qdf_of_property_read_u32);

/**
 * qdf_get_log_timestamp - get time stamp for logging
 * Return: QTIMER(19.2 MHz) clock ticks
 */
uint64_t qdf_get_log_timestamp(void)
{
	return __qdf_get_log_timestamp();
}
qdf_export_symbol(qdf_get_log_timestamp);

/**
 * qdf_reset_control_get - Get a reference to reset controller.
 * @dev: pointer to device
 * @id:  reset id name
 * Return: returns a struct reset_control.
 */
struct reset_control *qdf_reset_control_get(struct device *dev, const char *id)
{
        return __qdf_reset_control_get(dev, id);
}
qdf_export_symbol(qdf_reset_control_get);

/**
 * qdf_reset_control_deassert - Deassert the reset line.
 * @rstc:  reset controller.
 * Return: Returns reset controller id value
 */
int qdf_reset_control_deassert(struct reset_control *rstc)
{
        return __qdf_reset_control_deassert(rstc);
}
qdf_export_symbol(qdf_reset_control_deassert);

/**
 * qdf_reset_control_put - Free the reset controller
 * @rstc:  reset controller.
 * Return: none
 */
void qdf_reset_control_put(struct reset_control *rstc)
{
         __qdf_reset_control_put(rstc);
}
qdf_export_symbol(qdf_reset_control_put);

/**
 * qdf_reset_control_assert - assert the reset line.
 * @rstc:  reset controller.
 * Return: Returns reset controller id value
 */
int qdf_reset_control_assert(struct reset_control *rstc)
{
        return __qdf_reset_control_assert(rstc);
}
qdf_export_symbol(qdf_reset_control_assert);

/**
 * qdf_gpio_request_one - request a GPIO for initial configuration.
 * @gpio:   GPIO number
 * @flags:  GPIO configuration as specified by GPIOF_*
 * @label:  a literal description string of this GPIO
 * Return:  0 returns for successful gpio request.
 */
int qdf_gpio_request_one(unsigned gpio, unsigned long flags, const char *label)
{
        return __qdf_gpio_request_one(gpio, flags, label);
}
qdf_export_symbol(qdf_gpio_request_one);

/**
 * qdf_gpio_free - Free the GPIO Number.
 * @gpio:  GPIO number
 * Return: none
 */
void qdf_gpio_free(unsigned gpio)
{
        __qdf_gpio_free(gpio);
}
qdf_export_symbol(qdf_gpio_free);

/**
 * qdf_init_dummy_netdev - initialize a dummy network device for NAPI.
 * @netdev : a netdevice to initialize.
 * Return  : none
 */
void qdf_init_dummy_netdev(struct net_device *netdev)
{
    __qdf_init_dummy_netdev(netdev);
}
qdf_export_symbol(qdf_init_dummy_netdev);

/**
 * qdf_gpio_set_value_cansleep - Set the GPIO to sleep with specified value.
 * @led_gpio: GPIO number
 * @on_or_off: Value is used for switch-control.
 * Return: none
 */
void qdf_gpio_set_value_cansleep(u_int8_t led_gpio, int on_or_off)
{
     __qdf_gpio_set_value_cansleep(led_gpio, on_or_off);
}
qdf_export_symbol(qdf_gpio_set_value_cansleep);
