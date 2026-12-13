// CRT get_global_action_nolock: the address of the global handler slot for a signal, or null.
typedef void (__cdecl* SignalHandler_14158B264)(int);
extern SignalHandler_14158B264 g_0000000141D66348;   // 0x0000000141D66348
extern SignalHandler_14158B264 g_0000000141D66350;   // 0x0000000141D66350
extern SignalHandler_14158B264 g_0000000141D66358;   // 0x0000000141D66358
extern SignalHandler_14158B264 g_0000000141D66360;   // 0x0000000141D66360

// 0x000000014158B264
SignalHandler_14158B264* sub_000000014158B264(int nSignal)
{
    switch (nSignal)
    {
    case 2:  return &g_0000000141D66348;   // SIGINT
    case 21: return &g_0000000141D66350;   // SIGBREAK
    case 22:                               // SIGABRT
    case 6:  return &g_0000000141D66358;   // SIGABRT_COMPAT
    case 15: return &g_0000000141D66360;   // SIGTERM
    }
    return nullptr;
}
