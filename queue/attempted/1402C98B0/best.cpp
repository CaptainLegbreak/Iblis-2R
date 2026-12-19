#include <intrin.h>
#include <string.h>
#pragma function(memset)
#include <new>

struct D2AllocatorStrc
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

void sub_00000001407D0100();   // 0x00000001407D0100
extern char g_0000000141D0B100[];   // 0x0000000141D0B100
extern long long g_0000000141E15448;   // 0x0000000141E15448

struct D2Pair14029DB50Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
};

struct D2Object14029DB50Strc
{
    D2Pair14029DB50Strc tPair;          // 0x00
    int n10;                            // 0x10
    void* p18;                          // 0x18
    void* p20;                          // 0x20

    D2Object14029DB50Strc();   // 0x000000014029DB50
};

// The same five fields, set in place.
struct Slot_1402C98B0
{
    D2Pair14029DB50Strc tPair;          // 0x00
    int n10;                            // 0x10
    void* p18;                          // 0x18
    void* p20;                          // 0x20

    Slot_1402C98B0() : tPair(), n10(0), p18(nullptr), p20(nullptr) {}
};

struct Link_1402C98B0
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
    D2Pair14029DB50Strc tPair;          // 0x10
    int n20;                            // 0x20

    Link_1402C98B0() : p0(nullptr), p8(nullptr), tPair(), n20(0) {}
};

// Extra data for objects of type 1.
struct TypeOneData_1402C98B0
{
    char pad00[0x40];
    Link_1402C98B0 aLinks[2];           // 0x40
    void* p90;                          // 0x90
    void* p98;                          // 0x98
    char padA0[0x30];

    __forceinline TypeOneData_1402C98B0() : p90(nullptr), p98(nullptr) {}
};

// Extra data for objects of type 2.
struct TypeTwoData_1402C98B0
{
    char pad00[0x18];
    D2Object14029DB50Strc aFirst[4];    // 0x18
    D2Object14029DB50Strc aSecond[4];   // 0xB8
    D2Object14029DB50Strc aThird[2];    // 0x158
    Slot_1402C98B0 tLast;               // 0x1A8
    char pad1D0[0x18];

    __forceinline TypeTwoData_1402C98B0() {}
};

struct Seed_1402C98B0
{
    unsigned int nLow;
    unsigned int nHigh;
};

struct Game_1402C98B0
{
    char pad00[4];
    unsigned char nFlags;               // 0x04
    char pad05[0x1E4 - 5];
    Seed_1402C98B0 tSeed;               // 0x1E4
};

struct List_1402C98B0
{
    void* pFirst;
    void* pLast;

    List_1402C98B0() : pFirst(nullptr), pLast(nullptr) {}
};

struct Object_1402C98B0
{
    char pad00[8];
    unsigned int nInitSeed;             // 0x08
    char pad0C[0x0C];
    List_1402C98B0 tList;               // 0x18
    char pad28[8];
    Seed_1402C98B0 tSeed;               // 0x30
    char pad38[8];
    void* pData;                        // 0x40
    char pad48[8];
    unsigned int nFlags;                // 0x50
    char pad54[0x1C];
    unsigned char nKind;                // 0x70
    char pad71[3];
    int nType;                          // 0x74
    char pad78[0x18];
    Game_1402C98B0* pGame;              // 0x90
    char pad98[0x1B8 - 0x98];
    long long nId;                      // 0x1B8

    __forceinline Object_1402C98B0(Game_1402C98B0* pOwner) : pGame(pOwner) {}
};

__forceinline void* PoolAlloc_1402C98B0(unsigned long long nSize)
{
    sub_00000001407D0100();
    return ((D2AllocatorStrc*)g_0000000141D0B100)->Alloc(nSize, 16);
}

inline unsigned long long Roll_1402C98B0(Seed_1402C98B0* pSeed)
{
    unsigned long long nValue = pSeed->nHigh + 0x6AC690C5ull * pSeed->nLow;
    pSeed->nHigh = (unsigned int)(nValue >> 32);
    pSeed->nLow = (unsigned int)nValue;
    return nValue;
}

// Creates an object of the given type for a game, seeded from the game's seed, with its type's extra data.
// 0x00000001402C98B0
Object_1402C98B0* sub_00000001402C98B0(Game_1402C98B0* pGame, int nType)
{
    Object_1402C98B0* pObject = (Object_1402C98B0*)PoolAlloc_1402C98B0(sizeof(Object_1402C98B0));
    memset(pObject, 0, sizeof(Object_1402C98B0));
    new (pObject) Object_1402C98B0(pGame);
    pObject->nType = nType;
    pObject->nKind = 4;
    pObject->nId = _InterlockedIncrement64(&g_0000000141E15448);
    unsigned int nRandom = (unsigned int)Roll_1402C98B0(&pGame->tSeed);
    unsigned long long nValue = 0x6AC690C5ull * nRandom + 0x29A;
    pObject->tSeed.nLow = (unsigned int)nValue;
    pObject->tSeed.nHigh = (unsigned int)(nValue >> 32);
    pObject->nInitSeed = (unsigned int)nValue;
    if (pGame->nFlags & 0x10)
        pObject->nFlags |= 0x40000;
    switch (nType)
    {
    case 1:
    {
        TypeOneData_1402C98B0* pData = (TypeOneData_1402C98B0*)PoolAlloc_1402C98B0(sizeof(TypeOneData_1402C98B0));
        memset(pData, 0, sizeof(TypeOneData_1402C98B0));
        new (pData) TypeOneData_1402C98B0;
        pObject->pData = pData;
        break;
    }
    case 2:
    {
        TypeTwoData_1402C98B0* pData = (TypeTwoData_1402C98B0*)PoolAlloc_1402C98B0(sizeof(TypeTwoData_1402C98B0));
        memset(pData, 0, sizeof(TypeTwoData_1402C98B0));
        new (pData) TypeTwoData_1402C98B0;
        pObject->pData = pData;
        break;
    }
    }
    return pObject;
}
