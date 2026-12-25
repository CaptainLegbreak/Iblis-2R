struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern _RTL_SRWLOCK g_0000000141D228B8;   // 0x0000000141D228B8
struct sub_0000000140B4D810_Object;
extern sub_0000000140B4D810_Object g_0000000141D22820;   // 0x0000000141D22820
void sub_0000000140B4DDE0(sub_0000000140B4D810_Object* pPool, void* pItem);   // 0x0000000140B4DDE0
// iblis: differs the same function, seen through the types this unit names
struct Light_140087830
{
    int nUnitType;                          // 0x00
    int nUnitId;                            // 0x04
    bool bServer;                           // 0x08
    int nKind;                              // 0x0C
    int nX;                                 // 0x10
    int nY;                                 // 0x14
    int nRadius;                            // 0x18
    int nWanted;                            // 0x1C
    int bFading;                            // 0x20
    Light_140087830* pNext;                 // 0x28
    int n30;                                // 0x30
    void* pExtra;                           // 0x38
};
void sub_0000000140087A40(Light_140087830* pLight);   // 0x0000000140087A40
struct Unit;
struct D2UnitStrc;
struct Unit_140237420;
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
extern UnitHashTable_140067470 g_0000000141DD0B10[];   // 0x0000000141DD0B10
int sub_0000000140237420(Unit_140237420* pUnit);   // 0x0000000140237420
int sub_00000001402374A0(D2UnitStrc* pUnit);   // 0x00000001402374A0

inline Unit* FindIn(UnitHashTable_140067470* p, int nUnitId, int nUnitType) { return sub_0000000140067470(&p[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType); }
inline UnitHashTable_140067470* GetTables(bool b) { if (b) return g_0000000141DD0B10; return g_0000000141DCF310; }
inline UnitHashTable_140067470 (*GetTablesP(bool b))[] { return b ? &g_0000000141DD0B10 : &g_0000000141DCF310; }
inline Unit* FindUnit_1400893F0(int nUnitId, int nUnitType, bool bServer)
{
    if (nUnitType == 6)
        return nullptr;
    return FindIn(*GetTablesP(bServer), nUnitId, nUnitType);
}
inline void FreeExtra_1400893F0(Light_140087830* pLight)
{
    void* pExtra = pLight->pExtra;
    pLight->n30 = 0;
    if (pExtra)
    {
        AcquireSRWLockExclusive(&g_0000000141D228B8);
        sub_0000000140B4DDE0(&g_0000000141D22820, pExtra);
        ReleaseSRWLockExclusive(&g_0000000141D228B8);
    }
    pLight->pExtra = nullptr;
}

// Keeps a light on its unit and brings its radius nearer to the one wanted. False when it has faded out and is gone.
// 0x00000001400893F0
bool sub_00000001400893F0(Light_140087830* pLight)
{
    if (!pLight->bFading)
    {
        Unit* pUnit = nullptr; if (pLight->nUnitType != 6) { if (pLight->bServer) pUnit = FindIn(g_0000000141DD0B10, pLight->nUnitId, pLight->nUnitType); else pUnit = FindIn(g_0000000141DCF310, pLight->nUnitId, pLight->nUnitType); }
        if (pUnit)
        {
            const int nX = sub_0000000140237420(reinterpret_cast<Unit_140237420*>(pUnit));
            const int nY = sub_00000001402374A0(reinterpret_cast<D2UnitStrc*>(pUnit));
            pLight->nX = (nX >> 13) + 4;
            pLight->nY = (nY >> 13) + 4;
        }
    }
    if (pLight->nWanted != pLight->nRadius)
    {
        if (pLight->nKind == 2)
            FreeExtra_1400893F0(pLight);
        if (pLight->nWanted > pLight->nRadius)
            pLight->nRadius += 8;
        else
            pLight->nRadius -= 8;
    }
    if (pLight->nRadius >= 0x100)
        pLight->nRadius = 0xF8;
    if (pLight->bFading && pLight->nRadius <= 0)
    {
        sub_0000000140087A40(pLight);
        return false;
    }
    return true;
}
