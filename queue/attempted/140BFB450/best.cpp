#include "D2R/BlzString.h"
extern const char g_000000014171A148[];   // 0x000000014171A148

struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820
struct Array_1406B4820
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned int nCapacity;                 // 0x10
    Array_1406B4820() : pData(0), nSize(0), nCapacity(0) {}
    ~Array_1406B4820() { sub_00000001406B4820(this); }
};

// The error a game-list request reports to its handler.
struct GameListError_140BFB450
{
    const void* pVtbl;                      // 0x00
    String_1400357E0 tMessage;              // 0x08
    unsigned long long n30;                 // 0x30
    Array_1406B4820 tDetails;               // 0x38

    GameListError_140BFB450() : pVtbl(g_000000014171A148) { n30 = 0; }
    ~GameListError_140BFB450() { pVtbl = g_000000014171A148; }
};

struct Handler_140BFA720;
void sub_0000000140BFA720(Handler_140BFA720* pHandler, unsigned long long nError, const char* pMessage, const void* pResult);   // 0x0000000140BFA720

struct Owner_140BFB450
{
    char pad00[8];
    int bAlive;                             // 0x08
};

struct RpcStatus_140BFB450
{
    unsigned int nFirst;                    // 0x00
    unsigned int nSecond;                   // 0x04
};

struct Callback_140BFB450
{
    char pad00[0x10];
    Owner_140BFB450* pOwner;                // 0x10
    Handler_140BFA720* pHandler;            // 0x18
};

inline bool Expired_140BFB450(const Owner_140BFB450* pOwner)
{
    bool bExpired;
    if (pOwner)
        bExpired = pOwner->bAlive == 0;
    else
        bExpired = true;
    return bExpired;
}

// Game-list RPC reply: when the owner is still alive, passes the result on, or on failure reports the RPC error.
// 0x0000000140BFB450
void sub_0000000140BFB450(Callback_140BFB450* pThis, const RpcStatus_140BFB450* pStatus, const void* pResult)
{
    RpcStatus_140BFB450 tStatus = *pStatus;
    Owner_140BFB450* pOwner = pThis->pOwner;
    if (Expired_140BFB450(pOwner))
        return;
    if (tStatus.nFirst == 0 && tStatus.nSecond == 0)
    {
        sub_0000000140BFA720(pThis->pHandler, 0, nullptr, pResult);
        return;
    }
    GameListError_140BFB450 tError;
    sub_0000000140BFA720(pThis->pHandler, ((unsigned long long)tStatus.nFirst << 32) | tStatus.nSecond, "[INTERNAL] GameList - RPC error", &tError);
}
