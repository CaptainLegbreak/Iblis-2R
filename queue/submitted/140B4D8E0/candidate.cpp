// The Debug build's source for this function (Iblis-2R-Debug 0x14379F8C0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
namespace dbg_14379F840 {
struct _bcObjectPoolBlock;
struct Object_14379F840_1;
struct Object_14379F840_2;
struct Object_14379F840_2
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4(void*);
};
struct Object_14379F840_1
{
    Object_14379F840_2* m_allocator;        // 0x00
    char _unk0x08[0x4];
    int m_objectsPerBlock;                  // 0x0C
    char _unk0x10[0x7C];
    int m_freed;                            // 0x8C
};
struct _bcObjectPoolBlock
{
    char _unk0x00[0x28];
    void* m_allocation;                     // 0x28
};

namespace _bcObjectPoolBase { void _DeleteBlock(Object_14379F840_1* pArg1, _bcObjectPoolBlock* block); }

static __forceinline void _bcObjectPoolBase::_DeleteBlock(Object_14379F840_1* pArg1, _bcObjectPoolBlock* block)
{
    void* allocation = block->m_allocation;
    pArg1->m_allocator->Slot4(allocation);
    pArg1->m_freed -= pArg1->m_objectsPerBlock;
}

}
namespace dbg_1437A1530 {
static __forceinline void* sub_00000001437A1530(void* pArg1, int nArg2)
{
    return (void*)((long long)pArg1 - (long long)nArg2);
}

}
namespace dbg_1437A0130 {
struct Object_142A3D5B0;
struct Object_142A3D5B0_1;
struct Object_142A3D5B0_2;
struct Object_142A3D5B0
{
    void* p00;                          // 0x00
};
struct Object_142A3D5B0_1
{
    Object_142A3D5B0_2* p00;            // 0x00
    Object_142A3D5B0* p08;              // 0x08
};
struct Object_142A3D5B0_2
{
    char _unk0x00[0x8];
    void* p08;                          // 0x08
};

static __forceinline void sub_00000001437A0130(Object_142A3D5B0_1* pArg1)
{
    pArg1->p08->p00 = pArg1->p00;
    pArg1->p00->p08 = pArg1->p08;
    pArg1->p08 = (Object_142A3D5B0*)pArg1;
    pArg1->p00 = (Object_142A3D5B0_2*)pArg1;
}

}
namespace dbg_1437A01D0 {
struct Object_142A3D520;
struct Object_142A3D520
{
    Object_142A3D520* p00;                  // 0x00
};

static __forceinline void* sub_00000001437A1530(void* a0, int a1) { return (void*)dbg_1437A1530::sub_00000001437A1530((void*)a0, a1); }
static __forceinline void sub_00000001437A0130(void* a0) { dbg_1437A0130::sub_00000001437A0130((dbg_1437A0130::Object_142A3D5B0_1*)a0); }

static __forceinline void* sub_00000001437A01D0(Object_142A3D520* pArg1)
{
    Object_142A3D520* pLocal1 = pArg1->p00;
    if (pLocal1 != pArg1)
    {
        sub_00000001437A0130(pLocal1);
        return sub_00000001437A1530(pLocal1, 0);
    }
    return nullptr;
}

}
struct PointerLess {};   // the empty comparison object of the sort
namespace dbg_1437A1660 {
struct Object_1405014A0;

void sub_00000001437A08D0(Object_1405014A0*, Object_1405014A0*, long long, PointerLess);   // 0x00000001404CF9C0

static __forceinline void sub_00000001437A1660(void* pArg1, void* pArg2, PointerLess nArg3)
{
    sub_00000001437A08D0((Object_1405014A0*)pArg1, (Object_1405014A0*)pArg2, (long long)((char*)pArg2 - (char*)pArg1) >> 3, nArg3);
}

}
namespace dbg_1437A1620 {
using dbg_1437A1660::sub_00000001437A1660;

static __forceinline void sub_00000001437A1620(void* pArg1, void* pArg2)
{
    sub_00000001437A1660(pArg1, pArg2, PointerLess());
}

}
namespace dbg_1437A1C00 {
struct Object_1437A1C00;
struct Object_1437A1C00
{
    char _unk0x00[0x18];
    unsigned int n18;                       // 0x18
    int n1C;                                // 0x1C
};

namespace _bcObjectPoolBlock { int Capacity(Object_1437A1C00* pArg1); }

static __forceinline int _bcObjectPoolBlock::Capacity(Object_1437A1C00* pArg1)
{
    return pArg1->n18 / pArg1->n1C;
}

}
namespace dbg_1437A1C80 {
struct Object_1437A1C00;
struct Object_1437A1C00
{
    char _unk0x00[0x20];
    int n20;                                // 0x20
};

namespace _bcObjectPoolBlock {
static __forceinline int Capacity(Object_1437A1C00* a0) { return dbg_1437A1C00::_bcObjectPoolBlock::Capacity((dbg_1437A1C00::Object_1437A1C00*)a0); }
}

namespace _bcObjectPoolBlock { bool IsEmpty(Object_1437A1C00* pArg1); }

static __forceinline bool _bcObjectPoolBlock::IsEmpty(Object_1437A1C00* pArg1)
{
    return pArg1->n20 == _bcObjectPoolBlock::Capacity(pArg1);
}

}
namespace dbg_1437A1D30 {
static __forceinline void* _bcObjectPoolAllocationToBlock(void* allocation, int nArg2)
{
    return (void*)((long long)allocation + (unsigned long long)(unsigned int)nArg2);
}

}
namespace dbg_1437A1DF0 {
static __forceinline int _bcObjectPoolRoundUpToNextMultiple(int value, int nArg2)
{
    return (unsigned int)(value + nArg2 - 1) / nArg2 * nArg2;
}

}
struct Object_14379F8C0;
struct Object_14379F8C0_1;
struct Object_14379F8C0_2;
struct Object_14379F8C0_3;
struct Object_14379F8C0_4;
struct Object_14379F8C0_4
{
    virtual void Slot0();
    virtual void* Slot1(void*, int);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4(void*);
};
struct Object_14379F8C0_3
{
    char _unk0x00[0x24];
    unsigned char n24;                      // 0x24
};
struct Object_14379F8C0_2
{
    char _unk0x00[0x24];
    unsigned char n24;                      // 0x24
};
struct Object_14379F8C0_1
{
    Object_14379F8C0_4* p00;                // 0x00
    int n08;                                // 0x08
    int n0C;                                // 0x0C
    char _unk0x10[0x18];
    unsigned char n28;                      // 0x28
    char _unk0x29[0xF];
    unsigned char n38;                      // 0x38
    char _unk0x39[0x3F];
    void** p78;                             // 0x78
    unsigned int n80;                       // 0x80
    unsigned int n84;                       // 0x84
    char _unk0x88[0x8];
    unsigned int n90;                       // 0x90
    unsigned int n94;                       // 0x94
};
struct Object_14379F8C0
{
    void* p00;                              // 0x00
};

namespace _bcObjectPoolBase {
static __forceinline void _DeleteBlock(void* a0, void* a1) { dbg_14379F840::_bcObjectPoolBase::_DeleteBlock((dbg_14379F840::Object_14379F840_1*)a0, (dbg_14379F840::_bcObjectPoolBlock*)a1); }
}
static __forceinline void* sub_00000001437A01D0(void* a0) { return (void*)dbg_1437A01D0::sub_00000001437A01D0((dbg_1437A01D0::Object_142A3D520*)a0); }
static __forceinline void sub_00000001437A1620(void* a0, void* a1) { dbg_1437A1620::sub_00000001437A1620((void*)a0, (void*)a1); }
namespace _bcObjectPoolBlock {
static __forceinline bool IsEmpty(void* a0) { return dbg_1437A1C80::_bcObjectPoolBlock::IsEmpty((dbg_1437A1C80::Object_1437A1C00*)a0); }
}
static __forceinline void* _bcObjectPoolAllocationToBlock(void* a0, int a1) { return (void*)dbg_1437A1D30::_bcObjectPoolAllocationToBlock((void*)a0, a1); }
static __forceinline int sub_00000001437A1DF0(int a0, int a1) { return dbg_1437A1DF0::_bcObjectPoolRoundUpToNextMultiple(a0, a1); }

namespace _bcObjectPoolBase { void _MergeAndCompact(Object_14379F8C0_1* pArg1); }

// 0x0000000140B4D8E0
void _bcObjectPoolBase::_MergeAndCompact(Object_14379F8C0_1* pArg1)
{
    int newCount = 0;
    Object_14379F8C0* pLocal2 = (Object_14379F8C0*)(&pArg1->n38);
    Object_14379F8C0* pLocal3 = pLocal2;
    for (Object_14379F8C0* pLocal4 = pLocal2 + 8; pLocal3 != pLocal4; ++pLocal3)
    {
        Object_14379F8C0* allocation = pLocal3;
        if (allocation->p00)
        {
            Object_14379F8C0_2* pLocal6 = (Object_14379F8C0_2*)_bcObjectPoolAllocationToBlock(allocation->p00, pArg1->n08 * pArg1->n0C);
            if (_bcObjectPoolBlock::IsEmpty(pLocal6))
                allocation->p00 = nullptr;
            else
            {
                pLocal6->n24 = 1;
                ++newCount;
            }
        }
    }
    sub_00000001437A1620(&pArg1->n38, &pArg1->p78);
    int oldCount = 0;
    for (unsigned int i = 0; i < pArg1->n80; ++i)
    {
        Object_14379F8C0_3* pLocal9 = (Object_14379F8C0_3*)_bcObjectPoolAllocationToBlock(pArg1->p78[(unsigned long long)i], pArg1->n08 * pArg1->n0C);
        if (_bcObjectPoolBlock::IsEmpty(pLocal9))
        {
            pLocal9->n24 = 0;
            pArg1->p78[(unsigned long long)i] = nullptr;
        }
        else
            ++oldCount;
    }
    unsigned int newCapacity = sub_00000001437A1DF0(oldCount + newCount, 8);
    void** newAllocation = (void**)pArg1->p00->Slot1((void*)((unsigned long long)newCapacity << 3), 16);
    void** writeCursor = newAllocation;
    void** sortedCursor = pArg1->p78;
    void** sortedCursorEnd = &pArg1->p78[(unsigned long long)pArg1->n80];
    void** scratchCursor = (void**)(&pArg1->n38);
    void** scratchCursorEnd = (void**)(&pArg1->p78);
    while (scratchCursor != scratchCursorEnd && !*scratchCursor)
    {
        ++scratchCursor;
    }
    while (sortedCursor != sortedCursorEnd || scratchCursor != scratchCursorEnd)
    {
        while (sortedCursor != sortedCursorEnd && !*sortedCursor)
        {
            ++sortedCursor;
        }
        if (scratchCursor != scratchCursorEnd && sortedCursor != sortedCursorEnd)
        {
            if (*scratchCursor < *sortedCursor)
            {
                *writeCursor = *scratchCursor;
                *scratchCursor = nullptr;
                ++scratchCursor;
            }
            else
            {
                *writeCursor = *sortedCursor;
                ++sortedCursor;
            }
            ++writeCursor;
        }
        else if (scratchCursor == scratchCursorEnd)
        {
            while (sortedCursor < sortedCursorEnd)
            {
                *writeCursor = *sortedCursor;
                ++sortedCursor;
                ++writeCursor;
                while (sortedCursor != sortedCursorEnd && !*sortedCursor)
                {
                    ++sortedCursor;
                }
            }
        }
        else if (sortedCursor == sortedCursorEnd)
        {
            while (scratchCursor < scratchCursorEnd)
            {
                *writeCursor = *scratchCursor;
                *scratchCursor = nullptr;
                ++scratchCursor;
                ++writeCursor;
            }
        }
    }
    if (pArg1->p78)
        pArg1->p00->Slot4(pArg1->p78);
    pArg1->p78 = newAllocation;
    pArg1->n80 = newCount + oldCount;
    pArg1->n84 = newCapacity;
    while (pArg1->n90 > pArg1->n94)
    {
        void* pLocal17 = sub_00000001437A01D0(&pArg1->n28);
        --pArg1->n90;
        _bcObjectPoolBase::_DeleteBlock(pArg1, pLocal17);
    }
}
