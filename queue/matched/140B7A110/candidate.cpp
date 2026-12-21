// libcurl's curl_multi_setopt.
#include <stdarg.h>

struct Multi_140B7A110
{
    unsigned int nType;                         // 0x000 (0xBAB1E for a multi handle)
    char pad004[0x60 - 0x004];
    void* pfnSocket;                            // 0x060
    void* pSocketUser;                          // 0x068
    void* pfnPush;                              // 0x070
    void* pPushUser;                            // 0x078
    char pad080[0x140 - 0x080];
    long nMaxConnects;                          // 0x140
    long nMaxHostConnections;                   // 0x144
    long nMaxTotalConnections;                  // 0x148
    char pad14C[0x150 - 0x14C];
    void* pfnTimer;                             // 0x150
    void* pTimerUser;                           // 0x158
    char pad160[0x170 - 0x160];
    unsigned int nMaxConcurrentStreams;         // 0x170
    char pad174[0x188 - 0x174];
    bool bMultiplexing;                         // 0x188
    char pad189;
    bool bInCallback;                           // 0x18A
};

// 0x0000000140B7A110
int sub_0000000140B7A110(Multi_140B7A110* multi, int option, ...)
{
    int res = 0;
    va_list param;

    if (!multi || multi->nType != 0xBAB1E)
        return 1;

    if (multi->bInCallback)
        return 8;

    va_start(param, option);

    switch (option)
    {
    case 20001:
        multi->pfnSocket = va_arg(param, void*);
        break;
    case 10002:
        multi->pSocketUser = va_arg(param, void*);
        break;
    case 20014:
        multi->pfnPush = va_arg(param, void*);
        break;
    case 10015:
        multi->pPushUser = va_arg(param, void*);
        break;
    case 3:
        multi->bMultiplexing = (va_arg(param, long) & 2) != 0;
        break;
    case 20004:
        multi->pfnTimer = va_arg(param, void*);
        break;
    case 10005:
        multi->pTimerUser = va_arg(param, void*);
        break;
    case 6:
        multi->nMaxConnects = va_arg(param, long);
        break;
    case 7:
        multi->nMaxHostConnections = va_arg(param, long);
        break;
    case 13:
        multi->nMaxTotalConnections = va_arg(param, long);
        break;
    case 8:
        break;
    case 30009:
        break;
    case 30010:
        break;
    case 10011:
        break;
    case 10012:
        break;
    case 16:
    {
        long streams = va_arg(param, long);
        if (streams < 1)
            streams = 100;
        multi->nMaxConcurrentStreams = (unsigned int)streams;
    }
    break;
    default:
        res = 6;
        break;
    }
    va_end(param);
    return res;
}
