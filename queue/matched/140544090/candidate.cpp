#include <intrin.h>
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
// 0x0000000140BB4BD0
IAllocator_415AEB00* sub_0000000140BB4BD0();

struct IAllocator { virtual void Slot0(); virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
struct DefaultAllocator { const void* pVtbl; };
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

struct RefCountBase_140544090
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;
    volatile long nWeaks;
};

struct Element_0000000140548120;
// 0x0000000140548120
void sub_0000000140548120(Element_0000000140548120* pFirst, Element_0000000140548120* pLast);
struct Array_140545500;
// 0x0000000140545500
void sub_0000000140545500(Array_140545500* pArray);
struct PointerArray_1405455B0;
// 0x00000001405455B0
void sub_00000001405455B0(PointerArray_1405455B0* pArray);
struct D2BucketTable;
// 0x0000000140085E30
void sub_0000000140085E30(D2BucketTable* pTable);
struct Map_140545620;
// 0x0000000140545620
void sub_0000000140545620(Map_140545620* pMap);
struct Map_140545710;
// 0x0000000140545710
void sub_0000000140545710(Map_140545710* pMap);
struct Map_140545800;
// 0x0000000140545800
void sub_0000000140545800(Map_140545800* pMap);
struct Array_1405458F0;
// 0x00000001405458F0
void sub_00000001405458F0(Array_1405458F0* pArray);

struct Object_140544090
{
    char pad0[0xA0];
    char aArray0A0[0xF38 - 0xA0];
    char aMapF38[0x20];
    char aMapF58[0x20];
    char aMapF78[0x30];
    RefCountBase_140544090* pRef;          // 0xFA8
    char aTableFB0[0x20];
    char aArrayFD0[0x20];
    char aArrayFF0[0x20];
    void* pData1010; long long nCount1018; long long nCapacity1020;   // 0x1010
    void* pData1028; long long nCount1030; long long nCapacity1038;   // 0x1028
    char aArray1040[0x1558 - 0x1040];
    char* pElements;                        // 0x1558
    long long nCount;                       // 0x1560
    long long nCapacity;                    // 0x1568
};

// Destroys the object: frees its arrays and tables in reverse order, drops its shared reference, and frees itself when flags bit 0 is set.
// 0x0000000140544090
Object_140544090* sub_0000000140544090(Object_140544090* self, unsigned int flags)
{
    sub_0000000140548120((Element_0000000140548120*)self->pElements,
                         (Element_0000000140548120*)(self->pElements + self->nCount * 0x130));
    if (self->nCapacity >= 0)
    {
        void* p = self->pElements;
        sub_0000000140BB4BD0()->Free(p);
        self->pElements = nullptr;
    }
    sub_0000000140545500((Array_140545500*)self->aArray1040);
    if (self->nCapacity1038 >= 0)
    {
        void* p = self->pData1028;
        sub_0000000140BB4BD0()->Free(p);
        self->pData1028 = nullptr;
    }
    if (self->nCapacity1020 >= 0)
    {
        void* p = self->pData1010;
        sub_0000000140BB4BD0()->Free(p);
        self->pData1010 = nullptr;
    }
    sub_00000001405455B0((PointerArray_1405455B0*)self->aArrayFF0);
    sub_00000001405455B0((PointerArray_1405455B0*)self->aArrayFD0);
    sub_0000000140085E30((D2BucketTable*)self->aTableFB0);
    if (RefCountBase_140544090* r = self->pRef)
    {
        if (_InterlockedDecrement(&r->nUses) == 0)
        {
            r->Destroy();
            long n = _InterlockedExchangeAdd(&r->nWeaks, -1);
            --n;
            if (n == 0)
                r->DeleteThis();
        }
    }
    sub_0000000140545620((Map_140545620*)self->aMapF78);
    sub_0000000140545710((Map_140545710*)self->aMapF58);
    sub_0000000140545800((Map_140545800*)self->aMapF38);
    sub_00000001405458F0((Array_1405458F0*)self->aArray0A0);
    if (flags & 1)
    {
        if (!g_pAllocator)
        {
            g_DefaultAllocator.pVtbl = g_0000000141788AB8;
            g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
        }
        g_pAllocator->Free(self);
    }
    return self;
}
