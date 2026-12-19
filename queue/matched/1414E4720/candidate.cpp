// Replaces a shared value with a new one made from a type: allocates the shared block (counts 1/1), builds the
// value in the block's inline storage when the type fits, otherwise on the heap with a tagged pointer, then
// stores the new value and block and releases the old block.
#include "D2R/Allocator.h"
#include <intrin.h>

struct IAllocator_415AEB00;
typedef void* (*AllocFn_1414E4720)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_1414E4720 { void* pSlot0; AllocFn_1414E4720 pfnAlloc; };
struct IAllocator_415AEB00 { AllocatorVtbl_1414E4720* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct SharedBlock_1414E4720;
struct SharedBlockVtbl_1414E4720
{
    void* pSlot0;
    void* pSlot1;
    void (*pfnDestroy)(SharedBlock_1414E4720* pThis);
    void (*pfnDeleteThis)(SharedBlock_1414E4720* pThis);
};
extern const SharedBlockVtbl_1414E4720 g_00000001417C02C8;   // 0x00000001417C02C8

struct Layout_1414E4720
{
    unsigned long long nSize;
    unsigned long long nAlign;
    bool bInline;
};

struct TypeOps_1414E4720
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void GetLayout(Layout_1414E4720* pOut);
    virtual void Slot3();
    virtual void Construct(void* pWhere);
};

union TypeRef_1414E4720
{
    unsigned long long nTagged;
    unsigned char nTagByte;
    TypeOps_1414E4720 tOps;
};

static __forceinline void* AllocateHeap_1414E4720(unsigned long long nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    AllocFn_1414E4720 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    return pfnAlloc(pAllocator, nSize, 0x10);
}

struct AnyValue_1414E4720
{
    unsigned long long nStorage;
    unsigned long long aRest[4];

    AnyValue_1414E4720(TypeRef_1414E4720* pType)
    {
        nStorage = 1;
        TypeOps_1414E4720* pOps;
        if (pType->nTagByte & 1)
        {
            pOps = (TypeOps_1414E4720*)(pType->nTagged & ~1ull);
            if (!pOps)
                return;
        }
        else
        {
            pOps = &pType->tOps;
        }
        Layout_1414E4720 tLayout;
        pOps->GetLayout(&tLayout);
        void* pWhere;
        unsigned long long nSize = tLayout.nSize;
        if (tLayout.bInline && nSize <= sizeof(*this) && tLayout.nAlign <= 8)
        {
            pWhere = this;
        }
        else
        {
            void* pHeap = AllocateHeap_1414E4720(nSize);
            pWhere = pHeap;
            if (pHeap != this)
                nStorage = (unsigned long long)pHeap | 1;
        }
        pOps->Construct(pWhere);
    }
};

struct SharedBlock_1414E4720
{
    const SharedBlockVtbl_1414E4720* pVtbl;
    long nUses;
    long nWeaks;
    AnyValue_1414E4720 tValue;

    SharedBlock_1414E4720(TypeRef_1414E4720* pType)
        : nUses(1), nWeaks(1), tValue((pVtbl = &g_00000001417C02C8, pType))
    {
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Holder_1414E4720
{
    unsigned char pad00[0x28];
    AnyValue_1414E4720* pValue;       // 0x28
    SharedBlock_1414E4720* pBlock;    // 0x30
};

// 0x00000001414E4720
void sub_00000001414E4720(Holder_1414E4720* pThis, TypeRef_1414E4720* pType)
{
    SharedBlock_1414E4720* pBlock = new SharedBlock_1414E4720(pType);
    SharedBlock_1414E4720* pOld = pThis->pBlock;
    pThis->pValue = &pBlock->tValue;
    pThis->pBlock = pBlock;
    if (pOld)
    {
        if (_InterlockedDecrement(&pOld->nUses) == 0)
        {
            pOld->pVtbl->pfnDestroy(pOld);
            long nWeaks = _InterlockedExchangeAdd(&pOld->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pOld->pVtbl->pfnDeleteThis(pOld);
        }
    }
}
