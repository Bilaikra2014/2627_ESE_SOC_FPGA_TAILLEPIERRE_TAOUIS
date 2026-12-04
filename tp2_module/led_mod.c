#include <linux/init.h>
#include <linux/io.h>
#include <linux/jiffies.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/proc_fs.h>
#include <linux/timer.h>
#include <linux/uaccess.h>

#define GPIO1_BASE_ADDR         0xFF709000UL
#define GPIO1_SIZE              0x1000UL
#define GPIO_SWPORTA_DR_OFFSET  0x00
#define GPIO_SWPORTA_DDR_OFFSET 0x04
#define LED_MASK                (1U << 24)

static char *proc_name = "led_period";
module_param(proc_name, charp, 0444);
MODULE_PARM_DESC(proc_name, "Nom du fichier dans /proc");

static void __iomem *gpio1_base;
static struct timer_list blink_timer;
static struct proc_dir_entry *proc_file;
static unsigned int period_ms = 500;
static bool led_state = false;

static void blink_timer_callback(struct timer_list *t) {
    u32 val = ioread32(gpio1_base + GPIO_SWPORTA_DR_OFFSET);

    led_state = !led_state;
    if (led_state)
        iowrite32(val | LED_MASK, gpio1_base + GPIO_SWPORTA_DR_OFFSET);
    else
        iowrite32(val & ~LED_MASK, gpio1_base + GPIO_SWPORTA_DR_OFFSET);

    mod_timer(&blink_timer, jiffies + msecs_to_jiffies(period_ms));
}

static ssize_t proc_read(struct file *file, char __user *buf, size_t count, loff_t *ppos) {
    char kbuf[32];
    int len = scnprintf(kbuf, sizeof(kbuf), "%u\n", period_ms);
    return simple_read_from_buffer(buf, count, ppos, kbuf, len);
}

static ssize_t proc_write(struct file *file, const char __user *buf, size_t count, loff_t *ppos) {
    char kbuf[32];
    unsigned int new_period;

    if (count >= sizeof(kbuf))
        return -EINVAL;
    if (copy_from_user(kbuf, buf, count))
        return -EFAULT;
    kbuf[count] = '\0';

    if (kstrtouint(kbuf, 10, &new_period) < 0 || new_period == 0)
        return -EINVAL;

    period_ms = new_period;
    mod_timer(&blink_timer, jiffies + msecs_to_jiffies(period_ms));
    return count;
}

static const struct proc_ops led_proc_ops = {
    .proc_read  = proc_read,
    .proc_write = proc_write,
};

static int __init led_mod_init(void) {
    u32 val;

    gpio1_base = ioremap(GPIO1_BASE_ADDR, GPIO1_SIZE);
    if (!gpio1_base)
        return -ENOMEM;

    val = ioread32(gpio1_base + GPIO_SWPORTA_DDR_OFFSET);
    iowrite32(val | LED_MASK, gpio1_base + GPIO_SWPORTA_DDR_OFFSET);

    proc_file = proc_create(proc_name, 0666, NULL, &led_proc_ops);
    if (!proc_file) {
        iounmap(gpio1_base);
        return -ENOMEM;
    }

    timer_setup(&blink_timer, blink_timer_callback, 0);
    mod_timer(&blink_timer, jiffies + msecs_to_jiffies(period_ms));

    pr_info("led_mod: charge (/proc/%s, periode=%u ms)\n", proc_name, period_ms);
    return 0;
}

static void __exit led_mod_exit(void) {
    u32 val;

    timer_delete_sync(&blink_timer);
    remove_proc_entry(proc_name, NULL);

    val = ioread32(gpio1_base + GPIO_SWPORTA_DR_OFFSET);
    iowrite32(val & ~LED_MASK, gpio1_base + GPIO_SWPORTA_DR_OFFSET);
    iounmap(gpio1_base);

    pr_info("led_mod: decharge proprement\n");
}

module_init(led_mod_init);
module_exit(led_mod_exit);
MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Module noyau clignotement LED DE10-Nano");
