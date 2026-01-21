#include <linux/init.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/ktime.h>
#include <linux/slab.h>
#include <linux/list.h>
#include "hello1.h"

MODULE_AUTHOR("IO-24 Student");
MODULE_DESCRIPTION("Lab 6: Hello 1 Module with Memory Fault Injection");
MODULE_LICENSE("GPL");

struct hello_data {
    struct list_head list;
    ktime_t time_before;
    ktime_t time_after;
};

static LIST_HEAD(hello_list);
static int print_count = 0; // Лічильник викликів

void print_hello(void)
{
    struct hello_data *item;
    
    print_count++;

    // Виділення пам'яті
    item = kmalloc(sizeof(*item), GFP_KERNEL);
    
    // Завдання 1.III: Примусова імітація помилки на 3-му виклику 
    if (print_count == 3) {
        pr_warn("Lab6: Simulating kmalloc failure at call #%d\n", print_count);
        kfree(item); // Звільняємо реальну пам'ять, якщо вона виділилась
        item = NULL; // Робимо вигляд, що пам'яті немає
    }

    if (!item) {
        pr_err("Memory allocation failed (Simulated or Real)\n");
        return;
    }

    item->time_before = ktime_get();
    pr_info("Hello, world!\n");
    item->time_after = ktime_get();

    list_add_tail(&item->list, &hello_list);
}
EXPORT_SYMBOL(print_hello);

static int __init hello1_init(void)
{
    pr_info("Module hello1 loaded\n");
    return 0;
}

static void __exit hello1_exit(void)
{
    struct hello_data *item, *tmp;
    ktime_t duration;

    list_for_each_entry_safe(item, tmp, &hello_list, list) {
        duration = ktime_sub(item->time_after, item->time_before);
        pr_info("Printing took: %lld ns\n", ktime_to_ns(duration));
        list_del(&item->list);
        kfree(item);
    }
    pr_info("Module hello1 unloaded\n");
}

module_init(hello1_init);
module_exit(hello1_exit);
