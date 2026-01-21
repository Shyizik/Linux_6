#include <linux/init.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/moduleparam.h>
#include <linux/bug.h> /* Додано для BUG_ON */
#include "hello1.h"

MODULE_AUTHOR("IO-24 Student");
MODULE_DESCRIPTION("Lab 6: Hello 2 Module with BUG_ON");
MODULE_LICENSE("GPL");

static uint howmany = 1;
module_param(howmany, uint, 0644);
MODULE_PARM_DESC(howmany, "Number of prints");

static int __init hello2_init(void)
{
    int i;

    // Завдання 1.I: BUG_ON замість повернення помилки 
    // Якщо howmany > 10, ядро "впаде" з помилкою.
    BUG_ON(howmany > 10);

    if (howmany == 0 || (howmany >= 5 && howmany <= 10)) {
        pr_warn("Warning: howmany is %d (special range)\n", howmany);
    }

    for (i = 0; i < howmany; i++) {
        print_hello();
    }

    return 0;
}

static void __exit hello2_exit(void)
{
    pr_info("Module hello2 unloaded\n");
}

module_init(hello2_init);
module_exit(hello2_exit);
