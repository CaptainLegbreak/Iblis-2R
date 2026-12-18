// True when a debugger is attached.

extern "C" __declspec(dllimport) int __stdcall IsDebuggerPresent();

// 0x0000000141255A10
bool sub_0000000141255A10()
{
    return IsDebuggerPresent() == 1;
}
