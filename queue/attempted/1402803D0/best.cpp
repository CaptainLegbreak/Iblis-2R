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

void sub_000000014075F1C0();   // 0x000000014075F1C0
extern char g_0000000141C1BEE0[];   // 0x0000000141C1BEE0
extern long long g_0000000141D261C8;   // 0x0000000141D261C8

struct D2Pair140255E30Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
};

struct D2Object140255E30Strc
{
    D2Pair140255E30Strc tPair;          // 0x00
    int n10;                            // 0x10
    void* p18;                          // 0x18
    void* p20;                          // 0x20

    D2Object140255E30Strc();   // 0x0000000140255E30
};

// The same five fields, set in place.
struct Slot_1402803D0
{
    D2Pair140255E30Strc tPair;          // 0x00
    int n10;                            // 0x10
    void* p18;                          // 0x18
    void* p20;                          // 0x20

    Slot_1402803D0() : tPair(), n10(0), p18(nullptr), p20(nullptr) {}
};

struct Link_1402803D0
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
    D2Pair140255E30Strc tPair;          // 0x10
    int n20;                            // 0x20

    Link_1402803D0() : p0(nullptr), p8(nullptr), tPair(), n20(0) {}
};

// Extra data for objects of type 1.
struct TypeOneData_1402803D0
{
    char pad00[0x40];
    Link_1402803D0 aLinks[2];           // 0x40
    void* p90;                          // 0x90
    void* p98;                          // 0x98
    char padA0[0x30];

    __forceinline TypeOneData_1402803D0() : p90(nullptr), p98(nullptr) {}
};

// Extra data for objects of type 2.
struct TypeTwoData_1402803D0
{
    char pad00[0x18];
    D2Object140255E30Strc aFirst[4];    // 0x18
    D2Object140255E30Strc aSecond[4];   // 0xB8
    D2Object140255E30Strc aThird[2];    // 0x158
    Slot_1402803D0 tLast;               // 0x1A8
    char pad1D0[0x18];

    __forceinline TypeTwoData_1402803D0() {}
};

struct Seed_1402803D0
{
    unsigned int nLow;
    unsigned int nHigh;
};

struct Game_1402803D0
{
    char pad00[4];
    unsigned char nFlags;               // 0x04
    char pad05[0x1E4 - 5];
    Seed_1402803D0 tSeed;               // 0x1E4
};

struct List_1402803D0
{
    void* pFirst;
    void* pLast;

    List_1402803D0() : pFirst(nullptr), pLast(nullptr) {}
};

struct Object_1402803D0
{
    char pad00[8];
    unsigned int nInitSeed;             // 0x08
    char pad0C[0x0C];
    List_1402803D0 tList;               // 0x18
    char pad28[8];
    Seed_1402803D0 tSeed;               // 0x30
    char pad38[8];
    void* pData;                        // 0x40
    char pad48[8];
    unsigned int nFlags;                // 0x50
    char pad54[0x1C];
    unsigned char nKind;                // 0x70
    char pad71[3];
    int nType;                          // 0x74
    char pad78[0x18];
    Game_1402803D0* pGame;              // 0x90
    char pad98[0x1B8 - 0x98];
    long long nId;                      // 0x1B8

    __forceinline Object_1402803D0(Game_1402803D0* pOwner) : pGame(pOwner) {}
};

__forceinline void* PoolAlloc_1402803D0(unsigned long long nSize)
{
    sub_000000014075F1C0();
    return ((D2AllocatorStrc*)g_0000000141C1BEE0)->Alloc(nSize, 16);
}

inline unsigned long long Roll_1402803D0(Seed_1402803D0* pSeed)
{
    unsigned long long nValue = pSeed->nHigh + 0x6AC690C5ull * pSeed->nLow;
    pSeed->nHigh = (unsigned int)(nValue >> 32);
    pSeed->nLow = (unsigned int)nValue;
    return nValue;
}

// Creates an object of the given type for a game, seeded from the game's seed, with its type's extra data.
// 0x00000001402803D0
Object_1402803D0* sub_00000001402803D0(Game_1402803D0* pGame, int nType)
{
    Object_1402803D0* pObject = (Object_1402803D0*)PoolAlloc_1402803D0(sizeof(Object_1402803D0));
    memset(pObject, 0, sizeof(Object_1402803D0));
    new (pObject) Object_1402803D0(pGame);
    pObject->nType = nType;
    pObject->nKind = 4;
    pObject->nId = _InterlockedIncrement64(&g_0000000141D261C8);
    unsigned int nRandom = (unsigned int)Roll_1402803D0(&pGame->tSeed);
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
        TypeOneData_1402803D0* pData = (TypeOneData_1402803D0*)PoolAlloc_1402803D0(sizeof(TypeOneData_1402803D0));
        memset(pData, 0, sizeof(TypeOneData_1402803D0));
        new (pData) TypeOneData_1402803D0;
        pObject->pData = pData;
        break;
    }
    case 2:
    {
        TypeTwoData_1402803D0* pData = (TypeTwoData_1402803D0*)PoolAlloc_1402803D0(sizeof(TypeTwoData_1402803D0));
        memset(pData, 0, sizeof(TypeTwoData_1402803D0));
        new (pData) TypeTwoData_1402803D0;
        pObject->pData = pData;
        break;
    }
    }
    return pObject;
}
