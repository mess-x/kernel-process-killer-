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

## Purpose

I built this project to get practical experience with Windows kernel development and understand how user-mode applications interact with kernel-mode drivers

Currently tested in a virtual machine for learning purposes

<img width="973" height="456" alt="image" src="https://github.com/user-attachments/assets/3e1f802a-5878-45b6-900a-6ad8d32c57a4" />
