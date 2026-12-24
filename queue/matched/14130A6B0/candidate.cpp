extern "C" __declspec(dllimport) int __stdcall IsDebuggerPresent();

// Breaks into an attached debugger.
// 0x000000014130A6B0
void sub_000000014130A6B0()
{
    if (IsDebuggerPresent())
    {
        __debugbreak();
    }
}
