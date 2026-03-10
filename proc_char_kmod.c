#include <linux/init.h>
#include <linux/module.h>
#include <linux/proc_fs.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Mihai-Alexandru Radu <miihairadu@gmail.com>");
MODULE_DESCRIPTION("My first dynamically loadable kernel module.");

static struct proc_dir_entry *custom_proc_node;

static ssize_t mihai_read(struct file * file_pointer, 
                  char *user_space_buffer, 
                  size_t count, 
                  loff_t* offset) {
    char msg[] = "Ack!\n";
    size_t len = strlen(msg);
    int result;
    printk("mihai_read\n");

    if (*offset >= len)
        return 0;

    result = copy_to_user(user_space_buffer, msg, len);
    *offset += len;

    return len;
}

struct proc_ops driver_proc_ops = {
    .proc_read = mihai_read
};

static int mihai_module_init (void) {
    printk("mihai_module_init: entry\n");
    
    custom_proc_node = proc_create("mihai_driver",
                              0,
                              NULL,
                              &driver_proc_ops);
    
    if (custom_proc_node == NULL) {
        printk("mihai_module_init: error\n");
        return -1;
    }

    printk("mihai_module_init: exit\n");
    return 0;
}

static void mihai_module_exit (void) {
    printk("mihai_module_exit: entry\n");

    proc_remove(custom_proc_node);

    printk("mihai_module_exit: exit\n");
}

module_init(mihai_module_init);
module_exit(mihai_module_exit);