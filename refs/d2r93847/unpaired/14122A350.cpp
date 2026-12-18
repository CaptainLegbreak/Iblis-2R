// 0x000000014122A350  is a debugger attached? (Iblis-Codex's pairing to LOGMANAGER_CloseLogFiles does not fit)
extern "C" __declspec(dllimport) int __stdcall IsDebuggerPresent();

// 0x000000014122A350
bool sub_000000014122A350_IsDebuggerPresent()
{
    return IsDebuggerPresent() != 0;
}
