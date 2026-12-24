// CRT get_global_action_nolock: the address of the global handler slot for a signal, or null.
typedef void (__cdecl* SignalHandler_1414FCBA4)(int);
extern SignalHandler_1414FCBA4 g_0000000141C77148;   // 0x0000000141C77148
extern SignalHandler_1414FCBA4 g_0000000141C77150;   // 0x0000000141C77150
extern SignalHandler_1414FCBA4 g_0000000141C77158;   // 0x0000000141C77158
extern SignalHandler_1414FCBA4 g_0000000141C77160;   // 0x0000000141C77160

// 0x00000001414FCBA4
SignalHandler_1414FCBA4* sub_00000001414FCBA4(int nSignal)
{
    switch (nSignal)
    {
    case 2:  return &g_0000000141C77148;   // SIGINT
    case 21: return &g_0000000141C77150;   // SIGBREAK
    case 22:                               // SIGABRT
    case 6:  return &g_0000000141C77158;   // SIGABRT_COMPAT
    case 15: return &g_0000000141C77160;   // SIGTERM
    }
    return nullptr;
}
