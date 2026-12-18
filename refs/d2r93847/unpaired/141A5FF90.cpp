// The current process's id, widened to 64 bits.

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentProcessId();

// 0x0000000141A5FF90
unsigned long long sub_0000000141A5FF90()
{
    return GetCurrentProcessId();
}
