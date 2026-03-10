# Proc Character LKM (`proc_char_kmod`)

## Overview
A custom Loadable Kernel Module (LKM) written in C that creates a virtual character device within the Linux `/proc` filesystem. This module demonstrates safe user-space to kernel-space data transfers and was developed within an isolated Multipass virtualization environment to ensure host system stability.

Currently, the module implements custom read system call handlers, with write functionality and hardware (GPIO) bindings in active development.

## Core Concepts Demonstrated
* **Loadable Kernel Modules (LKM):** Dynamically loading and unloading kernel code without rebooting the system.
* **Linux VFS Integration:** Registering and managing entries within the `/proc` virtual filesystem.
* **Character Device Operations:** Implementing `file_operations` structures for custom read behaviors.
* **Kernel Memory Management:** Utilizing `copy_to_user` to safely cross the kernel boundary into user space.
* **Sandboxed Development:** Utilizing Ubuntu VMs via Canonical's Multipass for safe kernel module testing.

## Sandbox Setup (Multipass)
To prevent kernel panics on your host machine, this module is built to be tested in a VM.

```bash
# Launch a dedicated kernel development VM
multipass launch --name kernel-dev-env

# Enter the VM
multipass shell kernel-dev-env

# Install kernel headers and build tools
sudo apt update && sudo apt install build-essential linux-headers-$(uname -r) -y

```

## Build & Load Instructions

1. **Compile the module:**
```bash
make

```


2. **Insert the LKM into the kernel:**
```bash
sudo insmod proc_char_kmod.ko

```


3. **Verify successful load:**
```bash
dmesg | tail -n 5

```



## Usage

Read data directly from the kernel memory via the virtual file:

```bash
cat /proc/mihai_driver

```

## Unload

```bash
sudo rmmod proc_char_kmod

```



