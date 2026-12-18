// Breaks into the debugger when the condition fails, or when a debugger is attached.

extern "C" __declspec(dllimport) int __stdcall IsDebuggerPresent();

// 0x00000001419A25F0
void sub_00000001419A25F0(bool bCondition)
{
    if (!bCondition || IsDebuggerPresent())
    {
        __debugbreak();
    }
}
