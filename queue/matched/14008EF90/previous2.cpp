// iblis: std:c++17
struct sub_00000001407B6C00_Client
{
    char unk0x00[0x58];                                              // +0x00
    unsigned int (*pGetUser)();                                      // +0x58
    char unk0x60[0x20];                                              // +0x60
    void (*pRelease)(void* pObject);                                 // +0x80
    char unk0x88[0x8];                                               // +0x88
    void* (*pFindInterface)(void* pUser, const char* szVersion);     // +0x90
};

typedef sub_00000001407B6C00_Client* sub_00000001407B6C00_ClientPtr;
extern sub_00000001407B6C00_ClientPtr g_0000000141F40E20;   // 0x0000000141F40E20

extern char g_000000014198BDE8[];   // 0x000000014198BDE8
struct Context_140145EC0;
extern Context_140145EC0 g_000000014198BDF8;   // 0x000000014198BDF8
// iblis: differs this unit declares it on its own view of the same types
extern bool g_0000000141EC1681;   // 0x0000000141EC1681
extern unsigned char g_0000000141EC1682;   // 0x0000000141EC1682
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

struct Unit;
struct Unit_14008EF90
{
    char unk0x00[0x8];
    int nUnitGUID;                          // 0x08
};

Unit* sub_0000000140073B10(int nUnitId);   // 0x0000000140073B10
void sub_000000014008F300(int nUnitId, Unit_14008EF90* pTarget, int nValue1, int nValue2);   // 0x000000014008F300

struct Request_14008EF90
{
    Unit_14008EF90* pTarget;                // 0x00
    int nValue1;                            // 0x08
    int nValue2;                            // 0x0C
};

// The client's interface slot when a client is attached (its 0x80 entry hands back the slot for the key), else the
// built-in slot.
inline void** GetInterfaceSlot_14008EF90()
{
    if (g_0000000141F40E20)
        return ((void** (*)(void*))g_0000000141F40E20->pRelease)(g_000000014198BDE8);
    return ((void**)&g_000000014198BDF8);
}

// Forwards the request for the current player when the interface is up, both flags are set and the request's target is
// that player.
// 0x000000014008EF90
void sub_000000014008EF90(Request_14008EF90* pRequest)
{
    if (!*GetInterfaceSlot_14008EF90())
        return;
    if (!g_0000000141EC1682 || !(*(unsigned char*)&g_0000000141EC1681))
        return;
    const int nUnitId = g_PlayerIndex;
    Unit_14008EF90* pPlayer = (Unit_14008EF90*)sub_0000000140073B10(nUnitId);
    if (!pPlayer)
        return;
    Unit_14008EF90* pTarget = pRequest->pTarget;
    if ((!pTarget ? -1 : pTarget->nUnitGUID) != pPlayer->nUnitGUID)
        return;
    sub_000000014008F300(nUnitId, pTarget, pRequest->nValue1, pRequest->nValue2);
}
