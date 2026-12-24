// Reports whether the calling thread may proceed: yes when no owner thread is recorded or the caller is the owner,
// otherwise the calling thread's own thread_local flag (dynamically initialised, so it goes through the TLS guard).
extern unsigned long long g_0000000141DCE268;   // 0x0000000141DCE268
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern thread_local bool t_bAllowed_00000001412A3530;

// 0x00000001412A3530
bool sub_00000001412A3530()
{
    if (!g_0000000141DCE268 || g_0000000141DCE268 == GetCurrentThreadId())
        return true;
    return t_bAllowed_00000001412A3530;
}
