extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern unsigned long g_0000000141E538F4;   // 0x0000000141E538F4

// 0x00000001400460C0
// Stands for the dynamic initializer (??__E) of g_0000000141E538F4.
void sub_00000001400460C0()
{
    g_0000000141E538F4 = GetCurrentThreadId();
}
