// A global's dynamic initializer, written as a plain function (match.py cannot mark the compiler's ??__E symbol):
// records the current thread's id in 0x1435764B0.

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern unsigned long g_00000001435764B0;   // 0x00000001435764B0

// 0x0000000140053460
void sub_0000000140053460()
{
    g_00000001435764B0 = GetCurrentThreadId();
}
