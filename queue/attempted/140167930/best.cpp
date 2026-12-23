// Plays a unit's named effect through the next of the 250 global slots, or the plain path when effects are off.
// iblis: std:c++17
#include <new>
#include <utility>

struct IAllocator_140167930 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_140167930* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_1400A26C0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: storage not owned
    char aBuffer[160];                      // 0x18

    ~String_1400A26C0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Unit;
String_1400A26C0 sub_00000001400A26C0(Unit* pUnit);   // 0x00000001400A26C0

struct Handle_140663BF0;
void sub_0000000140663BF0(Handle_140663BF0* pHandle, const char* szName, void* pExtra);   // 0x0000000140663BF0
void sub_0000000140663DD0(Handle_140663BF0* pHandle);   // 0x0000000140663DD0

struct Pool_140BC8000;
extern Pool_140BC8000 g_0000000141E14800;   // 0x0000000141E14800
void* sub_0000000140BC8000(Pool_140BC8000* pPool);   // 0x0000000140BC8000

struct Handle_140663BF0
{
    void* pFirst;
    void* pSecond;

    Handle_140663BF0() : pFirst(nullptr), pSecond(nullptr) {}
    Handle_140663BF0(const char* szName) : pFirst(nullptr), pSecond(nullptr) { sub_0000000140663BF0(this, szName, nullptr); }
    Handle_140663BF0(Handle_140663BF0&& tOther) : pFirst(nullptr), pSecond(nullptr) { *this = std::move(tOther); }
    ~Handle_140663BF0() { sub_0000000140663DD0(this); }
    Handle_140663BF0& operator=(Handle_140663BF0&& tOther)
    {
        sub_0000000140663DD0(this);
        pFirst = tOther.pFirst;
        pSecond = tOther.pSecond;
        tOther.pFirst = nullptr;
        tOther.pSecond = nullptr;
        return *this;
    }

    static void* operator new(unsigned long long) { return sub_0000000140BC8000(&g_0000000141E14800); }
};

extern void* g_000000014171D610[];   // 0x000000014171D610
void sub_0000000140167B70(Handle_140663BF0* pHandle);   // 0x0000000140167B70
struct Slot_0000000141E128C0
{
    void** pVtbl;                           // 0x00  deleter
    void* pCapture;                         // 0x08
    bool bHasDeleter;                       // 0x10
    Handle_140663BF0* pHandle;              // 0x18

    void Reset(Handle_140663BF0* pNew)
    {
        Handle_140663BF0* pOld = pHandle;
        pHandle = pNew;
        if (pOld)
        {
            Handle_140663BF0* pReleased = pOld;
            ((void (*)(Slot_0000000141E128C0*, Handle_140663BF0**))pVtbl[1])(this, &pReleased);
        }
        if (bHasDeleter)
            ((void (*)(Slot_0000000141E128C0*, bool))pVtbl[0])(this, false);
        bHasDeleter = true;
        pCapture = (void*)&sub_0000000140167B70;
        pVtbl = g_000000014171D610;
    }
};
extern Slot_0000000141E128C0 g_0000000141E128C0[250];   // 0x0000000141E128C0
extern int g_0000000141EDAE40;   // 0x0000000141EDAE40

struct UI
{
    char aUnknown000[0xB9];
    bool bEnabled;                          // 0xB9
};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
extern float g_0000000141EDE590; // 0x0000000141EDE590

struct Point_140167930 { int nX; int nY; };

template <class T>
struct Optional_140167930
{
    T tValue;
    bool bHas;

    Optional_140167930(const Optional_140167930& tOther) : bHas(tOther.bHas) { if (bHas) tValue = tOther.tValue; }
    ~Optional_140167930() { bHas = false; }
};

void sub_00000001400A29A0(Unit* pUnit, Handle_140663BF0* pHandle, Point_140167930 tPoint, float fScale, Optional_140167930<float> tOptional);   // 0x00000001400A29A0
void sub_00000001400E1C20(Unit* pUnit, int nX, int nY, int nFlags);   // 0x00000001400E1C20

// 0x0000000140167930
void sub_0000000140167930(Unit* pUnit, Point_140167930 tPoint, float fScale, Optional_140167930<float> tOptional)
{
    if (!pUnit)
        return;

    bool bEnabled;
    if (g_0000000141EF6910)
        bEnabled = g_0000000141EF6910->bEnabled;
    else
        bEnabled = g_0000000141EDE590 > 0.0f;

    if (bEnabled)
    {
        String_1400A26C0 tName = sub_00000001400A26C0(pUnit);
        {
            Handle_140663BF0 tHandle(tName.pData);
            Handle_140663BF0* __restrict pNew = (Handle_140663BF0*)sub_0000000140BC8000(&g_0000000141E14800);
            pNew->pFirst = nullptr;
            pNew->pSecond = nullptr;
            *pNew = std::move(tHandle);

            g_0000000141E128C0[g_0000000141EDAE40].Reset(pNew);
        }

        sub_00000001400A29A0(pUnit, g_0000000141E128C0[g_0000000141EDAE40].pHandle, tPoint, fScale, tOptional);
        g_0000000141EDAE40 = (g_0000000141EDAE40 + 1) % 250;
    }
    else
    {
        sub_00000001400E1C20(pUnit, tPoint.nX, tPoint.nY, 0);
    }
}
