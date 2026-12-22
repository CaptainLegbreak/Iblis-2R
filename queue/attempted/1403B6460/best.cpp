// Finds the first unit, kind 0x1002 within 10 of the given unit's position, that the filter accepts: runs a search
// of the game's queue with a local request and returns the first unit found (or none).
struct D2DynamicPathStrc { unsigned short wOffsetX,wPosX,wOffsetY,wPosY; };

enum D2C_UnitTypes
{
    UNIT_PLAYER = 0,
    UNIT_MONSTER = 1,
    UNIT_OBJECT = 2,
    UNIT_MISSILE = 3,
    UNIT_ITEM = 4,
    UNIT_TILE = 5,
};

struct D2CoordStrc
{
    int nX;
    int nY;
};

struct D2StaticPathStrc
{
    void* pRoom;                                       // +0x00
    int nTargetX;                                      // +0x08
    int nTargetY;                                      // +0x0C
    D2CoordStrc tGameCoords;                           // +0x10
};

struct D2UnitStrc
{
    int dwUnitType;                                    // +0x00
    unsigned char pad0004[0x38 - 0x04];
    union
    {
        D2DynamicPathStrc* pDynamicPath;               // +0x38
        D2StaticPathStrc* pStaticPath;                 // +0x38
    };
};

inline int PATH_GetXPosition(D2DynamicPathStrc* hPath) {return hPath->wPosX;}
inline int PATH_GetYPosition(D2DynamicPathStrc* hPath) {return hPath->wPosY;}

static __forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nX;
    default:
        if (pUnit->pDynamicPath)
            return PATH_GetXPosition(pUnit->pDynamicPath);
        return 0;
    }
}

static __forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nY;
    default:
        if (pUnit->pDynamicPath)
            return PATH_GetYPosition(pUnit->pDynamicPath);
        return 0;
    }
}

struct D2ActiveRoomStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Params_1403AEB70
{
    int nType;                      // 0x00
    int n04;                        // 0x04
    long long n08;                  // 0x08
    D2UnitStrc* pUnit;              // 0x10
    long long n18;                  // 0x18
    int nFirst;                     // 0x20
    int nSecond;                    // 0x24
    int nThird;                     // 0x28
    int n2C;                        // 0x2C
    long long n30, n38, n40, n48, n50;   // 0x30
};

bool sub_00000001403B6420(D2UnitStrc* pUnit, void* pContext);   // 0x00000001403B6420

// The result list (data, size; its capacity heads the zeroed part), then the request.
struct Search_1403B6460
{
    D2UnitStrc** pData;                             // 0x00
    unsigned long long nSize;                       // 0x08
    struct alignas(16) Rest
    {
        long long nCapacity;                        // 0x10, negative: storage not owned
        D2ActiveRoomStrc* pRoom;                    // 0x18
        bool (*pfnFilter)(D2UnitStrc*, void*);      // 0x20
        Params_1403AEB70* pParams;                  // 0x28
        int n30;                                    // 0x30
        int nX;                                     // 0x34
        int nY;                                     // 0x38
        int nRadius;                                // 0x3C
    } t;

    Search_1403B6460() : pData(nullptr), nSize(0), t() {}
    ~Search_1403B6460()
    {
        if (t.nCapacity >= 0)
        {
            D2UnitStrc** p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Game_1403AEB70
{
    char pad000[0x106];
    unsigned char nQueue;           // 0x106
};
void sub_00000001402DFEC0(unsigned char nQueue, Search_1403B6460* pSearch);   // 0x00000001402DFEC0

// 0x00000001403B6460
D2UnitStrc* sub_00000001403B6460(Game_1403AEB70* pGame, void* pSource, D2UnitStrc* pUnit, void* pUnused, int nCount)
{
    if (!pSource || nCount <= 0 || !pUnit)
        return nullptr;
    int nX = UNITS_GetXPosition(pUnit);
    int nY = UNITS_GetYPosition(pUnit);
    Search_1403B6460 tSearch;
    Params_1403AEB70 tParams{};
    tParams.nType = 0x1002;
    tParams.nFirst = nX;
    tParams.nSecond = nY;
    tParams.nThird = 10;
    tSearch.t.pRoom = UNITS_GetRoom(pUnit);
    tSearch.t.pfnFilter = sub_00000001403B6420;
    tSearch.t.pParams = &tParams;
    tSearch.t.n30 = 0;
    tSearch.t.nX = nX;
    tSearch.t.nY = nY;
    tSearch.t.nRadius = 10;
    sub_00000001402DFEC0(pGame->nQueue, &tSearch);
    return tSearch.nSize ? tSearch.pData[0] : nullptr;
}
