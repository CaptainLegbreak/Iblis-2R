// The system time as a 64-bit FILETIME value (GetSystemTimeAsFileTime).

extern "C" __declspec(dllimport) void __stdcall GetSystemTimeAsFileTime(unsigned long long* pFileTime);

// 0x0000000141A60030
unsigned long long sub_0000000141A60030()
{
    unsigned long long nTime;
    GetSystemTimeAsFileTime(&nTime);
    return nTime;
}
