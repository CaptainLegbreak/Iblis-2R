extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
struct D2LevelStrc
{
    char pad000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct RoomEx_1401F76E0;
struct RoomList_140073A70
{
    RoomEx_1401F76E0** ppData;              // 0x00
    unsigned long long nSize;               // 0x08
};
struct RoomEx_1401F76E0
{
    char pad00[0x10];
    RoomList_140073A70 tNear;               // 0x10
    char pad20[0x40];
    int nTileX;                             // 0x60
    int nTileY;                             // 0x64
    char pad68[0x28];
    D2LevelStrc* pLevel;                    // 0x90
};
struct Room_1401F76E0
{
    char pad00[0x18];
    RoomEx_1401F76E0* pRoomEx;              // 0x18
    char pad20[0x60];
    int nSubtileX;                          // 0x80
    int nSubtileY;                          // 0x84
    int nSubtileWidth;                      // 0x88
    int nSubtileHeight;                     // 0x8C
    char pad90[0x20];
    Room_1401F76E0* pNext;                  // 0xB0
};
struct Holder_1401F80B0
{
    char pad00[0x18];
    Room_1401F76E0* pFirstRoom;             // 0x18
};
struct Portal_140073A70
{
    char pad000[0x1B6];
    unsigned short nX;                      // 0x1B6
    unsigned short nY;                      // 0x1B8
    unsigned char nPortalLevel;             // 0x1BA
    char pad1BB[2];
    unsigned char nVersion;                 // 0x1BD
};
struct Unit;
struct Table_1402444F0;
struct Param2_1401F76E0 { int value; };
extern Holder_1401F80B0* g_0000000141C790A8;   // 0x0000000141C790A8
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern char g_0000000141E9DE28[];   // 0x0000000141E9DE28
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
void sub_00000001401F76E0(unsigned char nVersion, void* pUnused, Param2_1401F76E0 nLevelId, int nX, int nY, Room_1401F76E0* pHint);   // 0x00000001401F76E0
void sub_00000001400678E0(Unit* pUnit, int nX, int nY, int nKind);   // 0x00000001400678E0
void Notify(char* pTarget, const void* pEvent);   // 0x000000014006E4A0
Table_1402444F0* sub_00000001402444F0();   // 0x00000001402444F0
void sub_0000000141524770();   // 0x0000000141524770

struct Initializer_140073A70
{
    Initializer_140073A70()
    {
        sub_00000001402444F0();
        atexit(sub_0000000141524770);
    }
};
inline char* GetWatchers()
{
    static Initializer_140073A70 s_tInit;
    return g_0000000141E9DE28;
}
inline Room_1401F76E0* FindRoom(const Holder_1401F80B0* pAct, int nX, int nY)
{
    if (!pAct)
        return nullptr;
    for (Room_1401F76E0* pRoom = pAct->pFirstRoom; pRoom; pRoom = pRoom->pNext)
    {
        if (nX >= pRoom->nSubtileX && nX < pRoom->nSubtileX + pRoom->nSubtileWidth && nY >= pRoom->nSubtileY && nY < pRoom->nSubtileY + pRoom->nSubtileHeight)
            return pRoom;
    }
    return nullptr;
}

// The player goes through a portal: loads the room behind it and the ones around that, puts the player there and tells the watchers.
// 0x0000000140073A70
void sub_0000000140073A70(Portal_140073A70* pPortal)
{
    const int nX = pPortal->nX;
    const int nY = pPortal->nY;
    const int nTileX = nX / 5;
    const int nTileY = nY / 5;
    const unsigned char nVersion = pPortal->nVersion;
    sub_00000001401F76E0(nVersion, nullptr, { pPortal->nPortalLevel }, nTileX, nTileY, nullptr);
    RoomEx_1401F76E0* const pRoomEx = FindRoom(g_0000000141C790A8, nX, nY)->pRoomEx;
    for (int i = 0; static_cast<unsigned long long>(i) < pRoomEx->tNear.nSize; ++i)
    {
        RoomEx_1401F76E0* const pNear = pRoomEx->tNear.ppData[i];
        if (pNear && pNear != pRoomEx)
            sub_00000001401F76E0(nVersion, nullptr, { pNear->pLevel->nLevelId }, pNear->nTileX, pNear->nTileY, nullptr);
    }
    sub_00000001400678E0(sub_000000014006B290(g_PlayerIndex), nX, nY, 1);
    char* const pWatchers = GetWatchers();
    Holder_1401F80B0* pAct = g_0000000141C790A8;
    Notify(pWatchers, &pAct);
}
