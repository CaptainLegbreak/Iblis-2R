extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern unsigned long g_0000000141D64558;   // 0x0000000141D64558

// 0x0000000140046010
// Stands for the dynamic initializer (??__E) of g_0000000141D64558.
void sub_0000000140046010()
{
    g_0000000141D64558 = GetCurrentThreadId();
}
