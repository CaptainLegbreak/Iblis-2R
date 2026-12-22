// makes an object for this thing, lists it, and readies it
#include <new>
struct IMemory_140A1A0C0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_140A1A0C0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

typedef struct Object_140A1A0C0* Entry_140A1A0C0;

struct Vector_140A1A0C0
{
    Entry_140A1A0C0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void MoveRange(Entry_140A1A0C0* p, Entry_140A1A0C0* pEnd, Entry_140A1A0C0* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            *pTo = *p;
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Entry_140A1A0C0* const pNew = static_cast<Entry_140A1A0C0*>(sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_140A1A0C0), 16));
            MoveRange(pData, pData + nSize, pNew);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline Entry_140A1A0C0& Add(struct Object_140A1A0C0* pNew);
};

__forceinline Entry_140A1A0C0& Vector_140A1A0C0::Add(struct Object_140A1A0C0* pNew)
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_140A1A0C0* const pTo = pData + nSize;
    *(pTo) = pNew;
    ++nSize;
    return *pTo;
}

struct Thing_140A1A0C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Find(const void* pKind, void** ppFound);
};
extern const char g_0000000141763590[];   // 0x0000000141763590
extern volatile long g_0000000141D0B0CC;   // 0x0000000141D0B0CC
extern const void* const g_0000000141763710[];   // 0x0000000141763710
extern const void* const g_0000000141765038[];   // 0x0000000141765038
extern const void* const g_0000000141763658[];   // 0x0000000141763658
extern "C" long _InterlockedIncrement(volatile long* p);
#pragma intrinsic(_InterlockedIncrement)
struct Parts_140A1A0C0
{
    void* p08;                              // 0x00
    void* p10;                              // 0x08
    void* a18[5];                           // 0x10
    int n40;                                // 0x38
    int n44;                                // 0x3C
    void* a48[2];                           // 0x40
};
struct Object_140A1A0C0
{
    int nId;                                // 0x00
    Parts_140A1A0C0 t08;                            // 0x08
    int n58;                                // 0x58
    char a60[0x80];                         // 0x60
    Thing_140A1A0C0* pE0 = nullptr;                 // 0xE0
    void* pE8 = nullptr;                    // 0xE8
    void* pF0 = nullptr;                    // 0xF0
    void* pF8 = nullptr;                    // 0xF8
    void* p100 = nullptr;                   // 0x100
    const void* const* pVtbl108 = g_0000000141763710;   // 0x108
    const void* const* pVtbl110 = g_0000000141765038;   // 0x110
    void* p118;                             // 0x118
    const void* const* pVtbl120 = g_0000000141763658;   // 0x120
    void* p128 = nullptr;                   // 0x128
    void* p130 = nullptr;                   // 0x130
    void* p138 = nullptr;                   // 0x138
    void* p140 = nullptr;                   // 0x140

    __forceinline Object_140A1A0C0(char* pHost) : nId(_InterlockedIncrement(&g_0000000141D0B0CC)), t08(), n58(0), p118(pHost + 0x290) {}
};
struct Owner_140A1A0C0
{
    char a00[0x10];                         // 0x00
    IMemory_140A1A0C0* pMemory;                     // 0x10
    void* p18;                              // 0x18
    char* pHost;                            // 0x20
    Vector_140A1A0C0 tObjects;                            // 0x28
};
void sub_0000000140A1A400(Owner_140A1A0C0* pOwner, Object_140A1A0C0* p);   // 0x0000000140A1A400

// 0x0000000140A1A0C0
void sub_140A1A0C0(Owner_140A1A0C0** ppOwner, Thing_140A1A0C0* pThing)
{
    void* pFound = nullptr;
    pThing->Find(g_0000000141763590, &pFound);
    Owner_140A1A0C0* const pOwner = *ppOwner;
    Object_140A1A0C0* const pNew = new (pOwner->pMemory->Allocate(sizeof(Object_140A1A0C0), 8)) Object_140A1A0C0(pOwner->pHost);
    Object_140A1A0C0* const p = (*ppOwner)->tObjects.Add(pNew);
    p->t08.n40 = static_cast<int>((*ppOwner)->tObjects.nSize) - 1;
    p->n58 = sizeof(Object_140A1A0C0);
    p->pE0 = pThing;
    p->t08.p10 = pFound;
    sub_0000000140A1A400(*ppOwner, p);
}
