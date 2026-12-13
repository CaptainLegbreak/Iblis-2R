// Reports whether the calling thread may proceed: yes when no owner thread is recorded or the caller is the owner,
// otherwise the calling thread's own thread_local flag (dynamically initialised, so it goes through the TLS guard).
extern unsigned long long g_0000000141EBD620;   // 0x0000000141EBD620
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern thread_local bool t_bAllowed_0000000141329AE0;

// 0x0000000141329AE0
bool sub_0000000141329AE0()
{
    if (!g_0000000141EBD620 || g_0000000141EBD620 == GetCurrentThreadId())
        return true;
    return t_bAllowed_0000000141329AE0;
}
