typedef unsigned long DWORD;
extern "C" __declspec(dllimport) DWORD __stdcall GetCurrentThreadId();

// Returns the calling thread's id.
// 0x0000000140BEA650
DWORD sub_0000000140BEA650()
{
    return GetCurrentThreadId();
}
