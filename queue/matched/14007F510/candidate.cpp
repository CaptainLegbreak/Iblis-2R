// iblis: std:c++17
struct sub_0000000140746EF0_Client
{
    char unk0x00[0x58];                                              // +0x00
    unsigned int (*pGetUser)();                                      // +0x58
    char unk0x60[0x20];                                              // +0x60
    void (*pRelease)(void* pObject);                                 // +0x80
    char unk0x88[0x8];                                               // +0x88
    void* (*pFindInterface)(void* pUser, const char* szVersion);     // +0x90
};

typedef sub_0000000140746EF0_Client* sub_0000000140746EF0_ClientPtr;
extern sub_0000000140746EF0_ClientPtr g_0000000141E51BB0;   // 0x0000000141E51BB0

extern char g_000000014189CDE8[];   // 0x000000014189CDE8
struct Context_1401203D0;
extern Context_1401203D0 g_000000014189CDF8;   // 0x000000014189CDF8
extern bool g_0000000141DD23A9;   // 0x0000000141DD23A9
extern unsigned char g_0000000141DD23AA;   // 0x0000000141DD23AA
extern int g_PlayerIndex;   // 0x0000000141DD2314

struct Unit;
struct Unit_14007F510
{
    char unk0x00[0x8];
    int nUnitGUID;                          // 0x08
};

Unit* sub_000000014006B290(int nUnitId);   // 0x000000014006B290
void sub_000000014007F880(int nUnitId, Unit_14007F510* pTarget, int nValue1, int nValue2);   // 0x000000014007F880

struct Request_14007F510
{
    Unit_14007F510* pTarget;                // 0x00
    int nValue1;                            // 0x08
    int nValue2;                            // 0x0C
};

// The client's interface slot when a client is attached (its 0x80 entry hands back the slot for the key), else the
// built-in slot.
inline void** GetInterfaceSlot_14007F510()
{
    if (g_0000000141E51BB0)
        return ((void** (*)(void*))g_0000000141E51BB0->pRelease)(g_000000014189CDE8);
    return ((void**)&g_000000014189CDF8);
}

// Forwards the request for the current player when the interface is up, both flags are set and the request's target is
// that player.
// 0x000000014007F510
void sub_000000014007F510(Request_14007F510* pRequest)
{
    if (!*GetInterfaceSlot_14007F510())
        return;
    if (!g_0000000141DD23AA || !(*(unsigned char*)&g_0000000141DD23A9))
        return;
    const int nUnitId = g_PlayerIndex;
    Unit_14007F510* pPlayer = (Unit_14007F510*)sub_000000014006B290(nUnitId);
    if (!pPlayer)
        return;
    Unit_14007F510* pTarget = pRequest->pTarget;
    if ((!pTarget ? -1 : pTarget->nUnitGUID) != pPlayer->nUnitGUID)
        return;
    sub_000000014007F880(nUnitId, pTarget, pRequest->nValue1, pRequest->nValue2);
}
