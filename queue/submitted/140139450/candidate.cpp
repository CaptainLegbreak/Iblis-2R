// Plays a unit's named effect through the next of the 250 global slots, or the plain path when effects are off.
// iblis: std:c++17
#include <new>
#include <utility>

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_140091DD0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: storage not owned
    char aBuffer[160];                      // 0x18

    ~String_140091DD0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Unit;
String_140091DD0 sub_0000000140091DD0(Unit* pUnit);   // 0x0000000140091DD0

struct Handle_1405F42B0;
void sub_00000001405F42B0(Handle_1405F42B0* pHandle, const char* szName, void* pExtra);   // 0x00000001405F42B0
// iblis: differs this unit declares it on its own view of the same types
void sub_00000001405F4490(Handle_1405F42B0* pHandle);   // 0x00000001405F4490
// iblis: differs this unit declares it on its own view of the same types

struct Pool_15B2CC0;
extern Pool_15B2CC0 g_0000000141D25580;   // 0x0000000141D25580
void* sub_0000000140B4DC60(Pool_15B2CC0* pPool);   // 0x0000000140B4DC60
// iblis: differs this unit declares it on its own view of the same types

struct Handle_1405F42B0
{
    void* pFirst;
    void* pSecond;

    Handle_1405F42B0() : pFirst(nullptr), pSecond(nullptr) {}
    Handle_1405F42B0(const char* szName) : pFirst(nullptr), pSecond(nullptr) { sub_00000001405F42B0(this, szName, nullptr); }
    Handle_1405F42B0(Handle_1405F42B0&& tOther) : pFirst(nullptr), pSecond(nullptr) { *this = std::move(tOther); }
    ~Handle_1405F42B0() { sub_00000001405F4490(this); }
    Handle_1405F42B0& operator=(Handle_1405F42B0&& tOther)
    {
        sub_00000001405F4490(this);
        pFirst = tOther.pFirst;
        pSecond = tOther.pSecond;
        tOther.pFirst = nullptr;
        tOther.pSecond = nullptr;
        return *this;
    }

    static void* operator new(unsigned long long) { return sub_0000000140B4DC60(&g_0000000141D25580); }
};

extern void* g_0000000141631550[];   // 0x0000000141631550
void sub_0000000140139690(Handle_1405F42B0* pHandle);   // 0x0000000140139690
// iblis: differs this unit declares it on its own view of the same types
struct PoolSlot_0000000141D23640
{
    void** pVtbl;                           // 0x00  deleter
    void* pCapture;                         // 0x08
    bool bHasDeleter;                       // 0x10
    Handle_1405F42B0* pMemory;              // 0x18

    void Reset(Handle_1405F42B0* pNew)
    {
        Handle_1405F42B0* pOld = pMemory;
        pMemory = pNew;
        if (pOld)
        {
            Handle_1405F42B0* pReleased = pOld;
            ((void (*)(PoolSlot_0000000141D23640*, Handle_1405F42B0**))pVtbl[1])(this, &pReleased);
        }
        if (bHasDeleter)
            ((void (*)(PoolSlot_0000000141D23640*, bool))pVtbl[0])(this, false);
        bHasDeleter = true;
        pCapture = (void*)&sub_0000000140139690;
        pVtbl = g_0000000141631550;
    }
};
extern PoolSlot_0000000141D23640 g_0000000141D23640[250];   // 0x0000000141D23640
static int g_0000000141DEBBD8;   // 0x0000000141DEBBD8

struct UI
{
    char aUnknown000[0xB9];
    bool bEnabled;                          // 0xB9
};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
extern float g_0000000141DEF328; // 0x0000000141DEF328

struct Point_140139450 { int nX; int nY; };

template <class T>
struct Optional_140139450
{
    T tValue;
    bool bHas;

    Optional_140139450(const Optional_140139450& tOther) : bHas(tOther.bHas) { if (bHas) tValue = tOther.tValue; }
    ~Optional_140139450() { bHas = false; }
};

void sub_00000001400920B0(Unit* pUnit, Handle_1405F42B0* pHandle, Point_140139450 tPoint, float fScale, Optional_140139450<float> tOptional);   // 0x00000001400920B0
void GFX_DrawItemCel(Unit* pUnit, int nX, int nY, int nFlags);   // 0x00000001400CA5E0
// iblis: differs this unit declares it on its own view of the same types

// 0x0000000140139450
void sub_0000000140139450(Unit* pUnit, Point_140139450 tPoint, float fScale, Optional_140139450<float> tOptional)
{
    if (!pUnit)
        return;

    bool bEnabled;
    if (g_0000000141E076A8)
        bEnabled = g_0000000141E076A8->bEnabled;
    else
        bEnabled = g_0000000141DEF328 > 0.0f;

    if (bEnabled)
    {
        String_140091DD0 tName = sub_0000000140091DD0(pUnit);
        {
            Handle_1405F42B0 tHandle(tName.pData);
            Handle_1405F42B0* pNew = (Handle_1405F42B0*)sub_0000000140B4DC60(&g_0000000141D25580);
            pNew->pFirst = nullptr;
            pNew->pSecond = nullptr;
            *pNew = std::move(tHandle);

            g_0000000141D23640[g_0000000141DEBBD8].Reset(pNew);
        }

        sub_00000001400920B0(pUnit, g_0000000141D23640[g_0000000141DEBBD8].pMemory, tPoint, fScale, tOptional);
        g_0000000141DEBBD8 = (g_0000000141DEBBD8 + 1) % 250;
    }
    else
    {
        GFX_DrawItemCel(pUnit, tPoint.nX, tPoint.nY, 0);
    }
}
