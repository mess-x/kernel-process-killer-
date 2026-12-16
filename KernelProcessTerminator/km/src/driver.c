// make sure to use this responsibly = ))))))
#include <ntifs.h>

#ifndef PROCESS_TERMINATE
#define PROCESS_TERMINATE 0x0001
#endif

#define IOCTL_KILL CTL_CODE(FILE_DEVICE_UNKNOWN, 0x800, METHOD_BUFFERED, FILE_ANY_ACCESS)

NTSTATUS DispatchCreateClose(PDEVICE_OBJECT DeviceObject, PIRP Irp)
{
    UNREFERENCED_PARAMETER(DeviceObject);

    Irp->IoStatus.Status = STATUS_SUCCESS;
    Irp->IoStatus.Information = 0;
    IoCompleteRequest(Irp, IO_NO_INCREMENT);

    return STATUS_SUCCESS;
}

NTSTATUS DispatchDeviceControl(PDEVICE_OBJECT DeviceObject, PIRP Irp)
{
    UNREFERENCED_PARAMETER(DeviceObject);

    NTSTATUS status = STATUS_INVALID_DEVICE_REQUEST;
    PIO_STACK_LOCATION stack = IoGetCurrentIrpStackLocation(Irp);
    ULONG code = stack->Parameters.DeviceIoControl.IoControlCode;

    if (code == IOCTL_KILL)
    {
        if (stack->Parameters.DeviceIoControl.InputBufferLength < sizeof(ULONG) ||
            Irp->AssociatedIrp.SystemBuffer == NULL)
            status = STATUS_INVALID_PARAMETER;
        else
        {
            ULONG pid = *(ULONG*)Irp->AssociatedIrp.SystemBuffer;

            if (pid == 0)
                status = STATUS_INVALID_PARAMETER;
            else
            {
                PEPROCESS process = NULL;
                HANDLE handle = NULL;

                status = PsLookupProcessByProcessId((HANDLE)(ULONG_PTR)pid, &process);

                if (NT_SUCCESS(status))
                {
                    status = ObOpenObjectByPointer(process, OBJ_KERNEL_HANDLE, NULL,
                        PROCESS_TERMINATE, *PsProcessType, KernelMode, &handle);

                    if (NT_SUCCESS(status))
                    {
                        status = ZwTerminateProcess(handle, STATUS_SUCCESS);
                        ZwClose(handle);
                    }

                    ObDereferenceObject(process);
                }
            }
        }
    }

    Irp->IoStatus.Status = status;
    Irp->IoStatus.Information = 0;
    IoCompleteRequest(Irp, IO_NO_INCREMENT);

    return status;
}

VOID Unload(PDRIVER_OBJECT DriverObject)
{
    UNICODE_STRING symbolicLink;
    RtlInitUnicodeString(&symbolicLink, L"\\DosDevices\\KillProc");
    IoDeleteSymbolicLink(&symbolicLink);

    if (DriverObject->DeviceObject)
        IoDeleteDevice(DriverObject->DeviceObject);
}

NTSTATUS DriverEntry(PDRIVER_OBJECT DriverObject, PUNICODE_STRING RegistryPath)
{
    UNREFERENCED_PARAMETER(RegistryPath);

    UNICODE_STRING deviceName;
    UNICODE_STRING symbolicLink;
    PDEVICE_OBJECT deviceObject = NULL;

    RtlInitUnicodeString(&deviceName, L"\\Device\\KillProc");
    RtlInitUnicodeString(&symbolicLink, L"\\DosDevices\\KillProc");

    NTSTATUS status = IoCreateDevice(DriverObject, 0, &deviceName,
        FILE_DEVICE_UNKNOWN, FILE_DEVICE_SECURE_OPEN, FALSE, &deviceObject);

    if (!NT_SUCCESS(status))
        return status;

    status = IoCreateSymbolicLink(&symbolicLink, &deviceName);

    if (!NT_SUCCESS(status))
    {
        IoDeleteDevice(deviceObject);
        return status;
    }

    DriverObject->MajorFunction[IRP_MJ_CREATE] = DispatchCreateClose;
    DriverObject->MajorFunction[IRP_MJ_CLOSE] = DispatchCreateClose;
    DriverObject->MajorFunction[IRP_MJ_DEVICE_CONTROL] = DispatchDeviceControl;
    DriverObject->DriverUnload = Unload;

    return STATUS_SUCCESS;
}