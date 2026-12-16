# Kernel Process Terminator

A Windows kernel development project focused on communication between User Mode and Kernel Mode

## About

This project consists of a kernel-mode driver and a user-mode application that communicate through a custom IOCTL interface

The user-mode application connects to the driver, accepts a process ID (PID), and sends a request to the driver to terminate the specified process

## Technologies

- C
- C++
- Windows Driver Kit (WDK)
- Visual Studio
- Windows Kernel APIs
- Win32 API

## Key Concepts

- Kernel device objects
- Symbolic links
- IRP dispatch routines
- IOCTL communication
- Process lookup and kernel object handling


## Checksums

SHA-256 hashes of the released binaries

**Kernel Mode Driver (.sys)**
```text
455a798c1e4aab76424d5506cdeaf5b0f1af837424e2784b1a3a6687a4246e19
```

**User Mode Client (.exe)**
```text
3a9179b241ef2eb28ae4fd0b8085d133452333f2739876463a89d67e948c8ce1
```


**Tested on a local virtual machine**

<img width="973" height="456" alt="image" src="https://github.com/user-attachments/assets/3e1f802a-5878-45b6-900a-6ad8d32c57a4" />
