extern "C" __declspec(dllimport) int __stdcall IsDebuggerPresent();

// Breaks into an attached debugger.
// 0x0000000141399510
void sub_0000000141399510()
{
    if (IsDebuggerPresent())
    {
        __debugbreak();
    }
}
