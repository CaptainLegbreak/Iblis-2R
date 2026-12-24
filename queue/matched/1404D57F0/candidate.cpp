#include <intrin.h>
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
// 0x0000000140B3AC60
IAllocator_415AEB00* sub_0000000140B3AC60();

struct IAllocator { virtual void Slot0(); virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
struct DefaultAllocator { const void* pVtbl; };
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

struct RefCountBase_1404D57F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;
    volatile long nWeaks;
};

struct Element_00000001404D98D0;
// 0x00000001404D98D0
void sub_00000001404D98D0(Element_00000001404D98D0* pFirst, Element_00000001404D98D0* pLast);
struct Array_1404D6CB0;
// 0x00000001404D6CB0
void sub_00000001404D6CB0(Array_1404D6CB0* pArray);
struct PointerArray_1404D6D60;
// 0x00000001404D6D60
void sub_00000001404D6D60(PointerArray_1404D6D60* pArray);
struct D2BucketTable;
// 0x0000000140077120
void sub_0000000140077120(D2BucketTable* pTable);
struct Map_1404D6DD0;
// 0x00000001404D6DD0
void sub_00000001404D6DD0(Map_1404D6DD0* pMap);
struct Map_1404D6EC0;
// 0x00000001404D6EC0
void sub_00000001404D6EC0(Map_1404D6EC0* pMap);
struct Map_1404D6FB0;
// 0x00000001404D6FB0
void sub_00000001404D6FB0(Map_1404D6FB0* pMap);
struct Array_1404D70A0;
// 0x00000001404D70A0
void sub_00000001404D70A0(Array_1404D70A0* pArray);

struct Object_1404D57F0
{
    char pad0[0xA0];
    char aArray0A0[0xF38 - 0xA0];
    char aMapF38[0x20];
    char aMapF58[0x20];
    char aMapF78[0x30];
    RefCountBase_1404D57F0* pRef;          // 0xFA8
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
// 0x00000001404D57F0
Object_1404D57F0* sub_00000001404D57F0(Object_1404D57F0* self, unsigned int flags)
{
    sub_00000001404D98D0((Element_00000001404D98D0*)self->pElements,
                         (Element_00000001404D98D0*)(self->pElements + self->nCount * 0x130));
    if (self->nCapacity >= 0)
    {
        void* p = self->pElements;
        sub_0000000140B3AC60()->Free(p);
        self->pElements = nullptr;
    }
    sub_00000001404D6CB0((Array_1404D6CB0*)self->aArray1040);
    if (self->nCapacity1038 >= 0)
    {
        void* p = self->pData1028;
        sub_0000000140B3AC60()->Free(p);
        self->pData1028 = nullptr;
    }
    if (self->nCapacity1020 >= 0)
    {
        void* p = self->pData1010;
        sub_0000000140B3AC60()->Free(p);
        self->pData1010 = nullptr;
    }
    sub_00000001404D6D60((PointerArray_1404D6D60*)self->aArrayFF0);
    sub_00000001404D6D60((PointerArray_1404D6D60*)self->aArrayFD0);
    sub_0000000140077120((D2BucketTable*)self->aTableFB0);
    if (RefCountBase_1404D57F0* r = self->pRef)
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
    sub_00000001404D6DD0((Map_1404D6DD0*)self->aMapF78);
    sub_00000001404D6EC0((Map_1404D6EC0*)self->aMapF58);
    sub_00000001404D6FB0((Map_1404D6FB0*)self->aMapF38);
    sub_00000001404D70A0((Array_1404D70A0*)self->aArray0A0);
    if (flags & 1)
    {
        if (!g_pAllocator)
        {
            g_DefaultAllocator.pVtbl = g_000000014169B820;
            g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
        }
        g_pAllocator->Free(self);
    }
    return self;
}
