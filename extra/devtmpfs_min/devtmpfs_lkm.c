// SPDX-License-Identifier: GPL-2.0-only
/*
 * Minimal devtmpfs-compatible filesystem for LKM mode.
 *
 * This is deliberately built only from exported kernel APIs
 * (register_filesystem + mount_nodev + simple_fill_super).  It provides a
 * real, mountable "devtmpfs" filesystem for Droidspaces hardware access;
 * device nodes are created and bind-mounted by Droidspaces userspace.
 */
#include <linux/module.h>
#include <linux/fs.h>
#include <linux/mount.h>
#include <linux/err.h>
#include <linux/magic.h>

#ifndef DEVTMPFS_MAGIC
#define DEVTMPFS_MAGIC 0x01021997
#endif

static const struct tree_descr devtmpfs_empty_files[] = {
	{ "" }
};

static int devtmpfs_fill_super(struct super_block *sb, void *data, int silent)
{
	return simple_fill_super(sb, DEVTMPFS_MAGIC, devtmpfs_empty_files);
}

static struct dentry *devtmpfs_mount(struct file_system_type *fs_type,
				     int flags, const char *dev_name, void *data)
{
	return mount_nodev(fs_type, flags, data, devtmpfs_fill_super);
}

static struct file_system_type devtmpfs_type = {
	.name = "devtmpfs",
	.mount = devtmpfs_mount,
	.owner = THIS_MODULE,
};

static int __init devtmpfs_lkm_init(void)
{
	int ret = register_filesystem(&devtmpfs_type);

	if (ret)
		pr_err("[devtmpfs_lkm] register_filesystem failed: %d\n", ret);
	else
		pr_info("[devtmpfs_lkm] registered devtmpfs (minimal LKM)\n");
	return ret;
}

static void __exit devtmpfs_lkm_exit(void)
{
	unregister_filesystem(&devtmpfs_type);
	pr_info("[devtmpfs_lkm] unregistered devtmpfs\n");
}

module_init(devtmpfs_lkm_init);
module_exit(devtmpfs_lkm_exit);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Minimal mountable devtmpfs for kernels built with CONFIG_DEVTMPFS=n");
MODULE_AUTHOR("easleyclaymore");
