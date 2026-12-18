// The current system time: reads a FILETIME through the function pointer 0x1428883E8 and converts its 64-bit
// value with 0x141233990. Written from the disassembly.

struct FILETIME
{
    unsigned int dwLowDateTime;
    unsigned int dwHighDateTime;
};

struct sub_000000014122C310_Time
{
    unsigned int nLow;
    unsigned int nHigh;
};

typedef void (__stdcall* sub_000000014122C310_GetTime)(FILETIME* pTime);

extern sub_000000014122C310_GetTime g_00000001428883E8;   // 0x00000001428883E8
unsigned long long sub_0000000141233990(sub_000000014122C310_Time tTime);   // 0x0000000141233990

// 0x000000014122C310
unsigned long long sub_000000014122C310()
{
    FILETIME tFileTime;
    g_00000001428883E8(&tFileTime);
    sub_000000014122C310_Time tTime;
    tTime.nHigh = tFileTime.dwHighDateTime;
    tTime.nLow = tFileTime.dwLowDateTime;
    return sub_0000000141233990(tTime);
}
