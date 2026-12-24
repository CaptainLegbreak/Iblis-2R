#include <intrin.h>
#include <new>
#include <string.h>

struct IAllocator_415AEB00;
struct AllocatorVtbl_1400AD4E0 { void* slots[1]; void* (*Allocate)(IAllocator_415AEB00*,unsigned long long,unsigned long long); void* slots10[2]; void (*Free)(IAllocator_415AEB00*,void*); };
struct IAllocator_415AEB00 { AllocatorVtbl_1400AD4E0* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Element_1400AD4E0 { unsigned int a; };
struct Array_00000001400AD110 { Element_1400AD4E0* pData; unsigned long long nCount; unsigned long long nCapacity:63; unsigned long long bNotOwned:1; };
// Reserves capacity for 4-byte elements, growing by half and retaining ownership of existing storage until copied.
// 0x00000001400AD4E0
static __declspec(noinline) void sub_00000001400AD4E0(Array_00000001400AD110* pThis,unsigned long long nRequired) {
    if(nRequired>pThis->nCapacity) {
        unsigned long long nCapacity=(pThis->nCapacity>>1)+pThis->nCapacity;
        if(nCapacity<nRequired) nCapacity=nRequired;
        pThis->nCapacity=nCapacity;
        IAllocator_415AEB00* pAlloc=sub_0000000140BB4BD0();
        void* (*pfnAlloc)(IAllocator_415AEB00*,unsigned long long,unsigned long long)=pAlloc->pVtbl->Allocate;
        Element_1400AD4E0* pNew=(Element_1400AD4E0*)pfnAlloc(pAlloc,nCapacity*4,16);
        Element_1400AD4E0* pDest=pNew;
        for(Element_1400AD4E0* pSrc=pThis->pData,*pEnd=pThis->pData+pThis->nCount;pSrc!=pEnd;++pSrc,++pDest) *pDest=*pSrc;
        if(!pThis->bNotOwned) {
            Element_1400AD4E0* pOld=pThis->pData;
            IAllocator_415AEB00* pFreeAlloc=sub_0000000140BB4BD0();
            pFreeAlloc->pVtbl->Free(pFreeAlloc,pOld);
        }
        pThis->pData=pNew;
        pThis->bNotOwned=0;
    }
}


__forceinline int* Find(int* p, int* pEnd, const int& nValue)
{
    for (; p != pEnd; ++p)
        if (*p == nValue)
            break;
    return p;
}

struct IdList_1403D0580
{
    int* pData;                             // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline int* begin() { return pData; }
    __forceinline int* end() { return pData + nSize; }

    __forceinline bool Contains(const int& nId)
    {
        return Find(pData, pData + nSize, nId) != pData + nSize;
    }

    __forceinline void PushBack(const int& nValue)
    {
        const unsigned long long nIndex = &nValue - pData;
        if (nSize == nCapacity)
            sub_00000001400AD4E0(reinterpret_cast<Array_00000001400AD110*>(this), nCapacity + 1);
        int nNew;
        if (nIndex < nSize)
            nNew = pData[nIndex];
        else
            nNew = nValue;
        pData[nSize] = nNew;
        ++nSize;
    }
};

struct ShortHashNode_1403D3200;
struct ShortHashTable_1403D3200
{
    unsigned long long nBucketCount;        // 0x00
    ShortHashNode_1403D3200** ppBuckets;    // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
int* sub_00000001403D3080(ShortHashTable_1403D3200* pMap, const short* pKey);   // 0x00000001403D3080

struct Game_1403D0580
{
    char unk0x00000[0x18FE8];
    IdList_1403D0580 tIds;                  // 0x18FE8
    char unk0x19000[8];
    ShortHashTable_1403D3200 tCounts;       // 0x19008
};

struct Event_1403C9BB0;
struct Unit_1403D0580
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int nUnitId;                            // 0x008
    int nMode;                              // 0x00C
    char unk0x010[0xE0 - 0x10];
    Event_1403C9BB0* last;                  // 0x0E0
    char unk0x0E8[0x124 - 0xE8];
    unsigned int dwFlags;                   // 0x124
    unsigned int dwFlagEx;                  // 0x128
};

struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
struct Heap;
struct Vtable
{
    void* slot0;
    void* (*Allocate)(Heap*, unsigned, unsigned);
};
struct Heap
{
    Vtable* pVtbl;
};
extern Heap g_0000000141D0B100;   // 0x0000000141D0B100
// iblis: differs typed view of actual heap allocator slot8.
int sub_00000001403D0470(void* pGame, void* pUnused, Unit_1403D0580* pUnit, void* pUnused2, void* pUnused3, unsigned short nKind);   // 0x00000001403D0470

#pragma pack(push, 1)
struct Event_1403C9BB0
{
    unsigned char type;
    char unknown[3]{};
    int x = 0, y = 0;
    int index, a, b, mode = 6, id = 0;
    void* context;
    Event_1403C9BB0 *next = nullptr, *previous = nullptr;
    Event_1403C9BB0() = default;
};
#pragma pack(pop)

__forceinline Event_1403C9BB0* AddEvent(Unit_1403D0580* object, int type, short index, int a, int b, void* context, int x, int y)
{
    sub_00000001407D0100();
    void* pMemory = g_0000000141D0B100.pVtbl->Allocate(&g_0000000141D0B100, sizeof(Event_1403C9BB0), 16);
    Event_1403C9BB0* event = static_cast<Event_1403C9BB0*>(pMemory);
    ::new (event) Event_1403C9BB0;
    _WriteBarrier();
    reinterpret_cast<unsigned int&>(event->id) = 0xFFFFFFFFu;
    event->type = static_cast<unsigned char>(type);
    event->index = index;
    event->context = context;
    event->a = a;
    event->b = b;
    event->previous = object->last;
    event->x = x;
    event->y = y;
    if (object->last)
        object->last->next = event;
    object->last = event;
    return event;
}

__forceinline bool IsMode(const Unit_1403D0580* pUnit, int nMode)
{
    return pUnit->nMode == nMode;
}

__forceinline bool IsDead(const Unit_1403D0580* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 0:
        return pUnit->nMode == 0 || pUnit->nMode == 17;
    case 1:
        return pUnit->nMode == 0 || pUnit->nMode == 12;
    default:
        if (pUnit->dwFlagEx & 0x4000000)
            return true;
        return false;
    }
}

__forceinline short GetKind(short nClassId)
{
    switch (nClassId)
    {
    case 0x2EC:
        return 0x2E9;
    case 0x2ED:
        return 0x2EA;
    case 0x2EE:
        return 0x2EB;
    }
    return -1;
}

__forceinline bool HasEvent(const Unit_1403D0580* pUnit, int nType, int nId, short nKind)
{
    for (Event_1403C9BB0* p = pUnit->last; p;)
    {
        Event_1403C9BB0* pPrevious = p->previous;
        if (p->x == nType && p->y == nId && p->index == nKind)
            return true;
        p = pPrevious;
    }
    return false;
}

__forceinline void Count(Game_1403D0580* pGame, const short& nKind)
{
    ++*sub_00000001403D3080(&pGame->tCounts, &nKind);
}

// Starts tracking a unit that is alive: notes its id, counts its kind, and hangs an event on it that takes both back.
// 0x00000001403D0580
void sub_00000001403D0580(Game_1403D0580* pGame, Unit_1403D0580* pUnit)
{
    if (!pUnit)
        return;
    if (pUnit->dwFlags & 0x10000)
        return;
    if (IsDead(pUnit))
        return;
    const int nId = pUnit->nUnitId;
    short nKind = GetKind(static_cast<short>(pUnit->dwClassId));
    short nKey = nKind;
    pUnit->dwFlags |= 0x4020000;
    if (!pGame->tIds.Contains(nId))
    {
        pGame->tIds.PushBack(nId);
        if (static_cast<unsigned short>(nKind - 0x2E9) <= 2)
        {
            int* pCount = sub_00000001403D3080(&pGame->tCounts, &nKey);
            nKind = nKey;
            ++*pCount;
        }

    }
    if (!HasEvent(pUnit, 0, nId, nKind))
        AddEvent(pUnit, 13, nKind, 0, 0, reinterpret_cast<void*>(&sub_00000001403D0470), 0, nId);
}
