#include "D2Assert.h"
// The Debug build's source for this function (Iblis-2R-Debug 0x140B00AA0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

#define BC_ASSERT(...) ((void)0)
struct Object_140B00AA0;
struct Object_140B00AA0_1;
struct Object_140B00AA0_1
{
    unsigned short n00;                     // 0x00
    unsigned short n02;                     // 0x02
    int n04;                                // 0x04
    Object_140B00AA0_1* p08;                // 0x08
};
struct Object_140B00AA0
{
    short n00;                              // 0x00
    char _unk0x02[0x6];
    Object_140B00AA0_1* p08;                // 0x08
};

struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
static __forceinline HeapInit_14075F1C0* Ask_sub_000000014075F1C0() { return sub_000000014075F1C0(); }
static __forceinline void* Call_sub_000000014075F1C0() { return (void*)Ask_sub_000000014075F1C0(); }

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0

// 0x00000001402969A0
void TEXT_AddNodeToTextList(Object_140B00AA0* pArg1, unsigned short nArg2, int nArg3)
{
    Object_140B00AA0* pTextHead = pArg1;
    D2_ASSERT(pTextHead);
    Object_140B00AA0_1* pLocal1 = pTextHead->p08;
    sub_000000014075F1C0();
    Object_140B00AA0_1* o_pLocal2 = (Object_140B00AA0_1*)((IAllocator_415AEB00*)&allocator)->Alloc(sizeof(Object_140B00AA0_1), 16);
    Object_140B00AA0_1*& pLocal2 = o_pLocal2;
    pLocal2->n02 = 0;
    pLocal2->p08 = pLocal1;
    pLocal2->n00 = nArg2;
    pLocal2->n04 = nArg3;
    pTextHead->p08 = pLocal2;
    ++pTextHead->n00;
}

