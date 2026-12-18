// Sleeps for the given milliseconds and returns 0.

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// 0x00000001415AC850
int sub_00000001415AC850(unsigned long dwMilliseconds)
{
    Sleep(dwMilliseconds);
    return 0;
}
