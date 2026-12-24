#include <new>

struct Owner_1408D2730;
void sub_00000001408D2730(Owner_1408D2730* pOwner, int nNewCount, unsigned int nOldCount);   // 0x00000001408D2730

struct SlotTag_1408C07B0 {};

inline void* __cdecl operator new(size_t, void* pWhere, SlotTag_1408C07B0) noexcept { return pWhere; }

namespace {
struct Slot_1408C07B0
{
    void* pData;
    int nCount;

    Slot_1408C07B0() : pData(0), nCount(0) {}
};

struct Object_1408C07B0
{
    int n00;
    void* p08;
    int n10;
    void* p18;
    int n20;
    char pad24[0x0C];
    int n30;
    char pad34[0x0C];
    void* a40[8];
    char pad80[4];
    int n84;
    void* p88;
    void* p90;
    char pad98[8];
    void* pA0;
    int nA8;
    void* pB0;
    int nB8;
    void* pC0;
    int nC8;
    char padCC[0x0C];
    void* pD8;
    void* pE0;
    void* pE8;
    unsigned char bF0;
    unsigned char aSlotBuf[2 * sizeof(Slot_1408C07B0) + 7];
    void* p118;
    void* p120;
    void* p128;

    __declspec(noinline) Object_1408C07B0();
};

}

// 0x00000001408C07B0
Object_1408C07B0::Object_1408C07B0()
{
    n00 = 0;
    p08 = 0;
    n10 = 0;
    p18 = 0;
    n20 = 0;
    n30 = 0;
    for (int i = 0; i < 8; ++i)
        a40[i] = 0;
    n84 = 0;
    p88 = 0;
    p90 = 0;
    pA0 = 0;
    nA8 = 0;
    pB0 = 0;
    nB8 = 0;
    pC0 = 0;
    nC8 = 0;
    pD8 = 0;
    pE0 = 0;
    pE8 = 0;
    bF0 = 0;
    Slot_1408C07B0* pSlot = (Slot_1408C07B0*)(((size_t)aSlotBuf + 7) & ~(size_t)7);
    for (int i = 0; i < 2; ++i)
        new (pSlot + i, SlotTag_1408C07B0()) Slot_1408C07B0();
    p118 = 0;
    p120 = 0;
    p128 = 0;
}

struct Handle_1408D9D60
{
    void* pData;                    // 0x00
    int nCount;                     // 0x08
    int nIndex;                     // 0x0C

    Handle_1408D9D60() : pData(nullptr), nCount(0), nIndex(-1) {}
};

struct EntryHead_1408D9D60
{
    int n00;                        // 0x00
    char pad04[4];
    bool b08;                       // 0x08
    char pad09[0x0F];
    Handle_1408D9D60 tHandle;       // 0x18
    bool b28;                       // 0x28
    char pad29[7];
    bool b30;                       // 0x30
    char pad31[7];

    EntryHead_1408D9D60() : n00(0), b08(false), b28(false), b30(false) {}
};

struct Entry_1408D9D60 : EntryHead_1408D9D60
{
    Object_1408C07B0 tObject;       // 0x38
    char pad168[0x10];
};

struct EntryTag_1408D9D60 {};
inline void* __cdecl operator new(size_t, void* pWhere, EntryTag_1408D9D60) noexcept { return pWhere; }

struct TripleArray_1408DCAB0
{
    Entry_1408D9D60* pData;         // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCount;            // 0x0C
};

bool sub_00000001408DCAB0(TripleArray_1408DCAB0* pArray, unsigned int nCount);   // 0x00000001408DCAB0

// Resizes the array to nSize entries: destroys the entries past the new size, or grows the storage (by half plus
// eight) and constructs the new entries. Fails when the storage cannot grow.
// 0x00000001408D9D60
bool sub_00000001408D9D60(TripleArray_1408DCAB0* pArray, unsigned int nSize)
{
    unsigned int nOldSize = pArray->nSize;
    if (nSize < nOldSize)
    {
        sub_00000001408D2730((Owner_1408D2730*)pArray->pData, nSize, nOldSize);
    }
    else if (nSize > nOldSize)
    {
        if (pArray->nCount == 0)
        {
            if (!sub_00000001408DCAB0(pArray, nSize))
                return false;
        }
        else if (nSize > pArray->nCount)
        {
            unsigned int nCount = !nSize ? 8 : nSize + 8 + (nSize >> 1);
            if (nCount < nSize || !sub_00000001408DCAB0(pArray, nCount))
                return false;
        }
        Entry_1408D9D60* pEnd = &pArray->pData[nSize];
        for (long long i = (int)(nOldSize - nSize); i < 0; ++i)
            new (&pEnd[i], EntryTag_1408D9D60()) Entry_1408D9D60;
    }
    pArray->nSize = nSize;
    return true;
}
