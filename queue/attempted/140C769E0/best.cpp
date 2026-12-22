#include "D2R/BlzString.h"
extern const char g_00000001418070B0[];   // 0x00000001418070B0

struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520
struct Array_140724520
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned int nCapacity;                 // 0x10
    Array_140724520() : pData(0), nSize(0), nCapacity(0) {}
    ~Array_140724520() { sub_0000000140724520(this); }
};

// The error a game-list request reports to its handler.
struct GameListError_140C769E0
{
    const void* pVtbl;                      // 0x00
    String_140035890 tMessage;              // 0x08
    unsigned long long n30;                 // 0x30
    Array_140724520 tDetails;               // 0x38

    GameListError_140C769E0() : pVtbl(g_00000001418070B0) { n30 = 0; }
    ~GameListError_140C769E0() { pVtbl = g_00000001418070B0; }
};

struct Handler_140C75CB0;
void sub_0000000140C75CB0(Handler_140C75CB0* pHandler, unsigned long long nError, const char* pMessage, const void* pResult);   // 0x0000000140C75CB0

struct Owner_140C769E0
{
    char pad00[8];
    int bAlive;                             // 0x08
};

struct RpcStatus_140C769E0
{
    unsigned int nFirst;                    // 0x00
    unsigned int nSecond;                   // 0x04
};

struct Callback_140C769E0
{
    char pad00[0x10];
    Owner_140C769E0* pOwner;                // 0x10
    Handler_140C75CB0* pHandler;            // 0x18
};

inline bool Expired_140C769E0(const Owner_140C769E0* pOwner)
{
    bool bExpired;
    if (pOwner)
        bExpired = pOwner->bAlive == 0;
    else
        bExpired = true;
    return bExpired;
}

// Game-list RPC reply: when the owner is still alive, passes the result on, or on failure reports the RPC error.
// 0x0000000140C769E0
void sub_0000000140C769E0(Callback_140C769E0* pThis, const RpcStatus_140C769E0* pStatus, const void* pResult)
{
    RpcStatus_140C769E0 tStatus = *pStatus;
    Owner_140C769E0* pOwner = pThis->pOwner;
    if (Expired_140C769E0(pOwner))
        return;
    if (tStatus.nFirst == 0 && tStatus.nSecond == 0)
    {
        sub_0000000140C75CB0(pThis->pHandler, 0, nullptr, pResult);
        return;
    }
    GameListError_140C769E0 tError;
    sub_0000000140C75CB0(pThis->pHandler, ((unsigned long long)tStatus.nFirst << 32) | tStatus.nSecond, "[INTERNAL] GameList - RPC error", &tError);
}
