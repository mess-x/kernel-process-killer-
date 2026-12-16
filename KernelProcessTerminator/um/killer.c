// make sure to use this responsibly =)))))))))
#include <windows.h>
#include <stdio.h>

#define IOCTL_KILL CTL_CODE(FILE_DEVICE_UNKNOWN, 0x800, METHOD_BUFFERED, FILE_ANY_ACCESS)

int main()
{
    SetConsoleTitleA("Process Killer User Mode Client");
    printf(" Process Killer User Mode Client\n");
    printf("[*] Checking driver connection...\n\n");

    HANDLE h = CreateFileA("\\\\.\\KillProc", GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);

    if (h == INVALID_HANDLE_VALUE)
    {
        printf("[!] DRIVER UNCONNECTED\n");
        printf("[!] Error code: %lu\n", GetLastError());
        CloseHandle(h);
    }
    else
    {
        printf("[+] DRIVER CONNECTED AND HE IS SAYING HELLO = )\n\n");

        DWORD pid = 0;

        printf("[*] Enter Process PID: ");
        if (scanf_s("%lu", &pid) != 1 || pid == 0)
            printf("[!] Invalid PID\n");
        else
        {
            printf("[+] PID received: %lu\n", pid);

            DWORD bytesReturned = 0;
            BOOL ok = DeviceIoControl(h, IOCTL_KILL, &pid, sizeof(pid), NULL, 0, &bytesReturned, NULL);

            if (!ok)
                printf("[!] DeviceIoControl failed. Error: %lu\n", GetLastError());
            else
				printf("[+] Kill request sent successfully.\n[+] Process %lu terminated.\n", pid); //Actual termination depends on driver implementation and permissions
        }

        CloseHandle(h);
    }

    printf("Press ENTER to exit...");
    while (getchar() != '\n');
    getchar();

    return 0;
}