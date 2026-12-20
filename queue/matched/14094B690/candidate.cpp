#include <new>

struct Owner_140944060;
void sub_0000000140944060(Owner_140944060* pOwner, int nNewCount, unsigned int nOldCount);   // 0x0000000140944060

struct SlotTag_140932020 {};

inline void* __cdecl operator new(size_t, void* pWhere, SlotTag_140932020) noexcept { return pWhere; }

namespace {
struct Slot_140932020
{
    void* pData;
    int nCount;

    Slot_140932020() : pData(0), nCount(0) {}
};

struct Object_140932020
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
    unsigned char aSlotBuf[2 * sizeof(Slot_140932020) + 7];
    void* p118;
    void* p120;
    void* p128;

    __declspec(noinline) Object_140932020();
};

}

// 0x0000000140932020
Object_140932020::Object_140932020()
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
    Slot_140932020* pSlot = (Slot_140932020*)(((size_t)aSlotBuf + 7) & ~(size_t)7);
    for (int i = 0; i < 2; ++i)
        new (pSlot + i, SlotTag_140932020()) Slot_140932020();
    p118 = 0;
    p120 = 0;
    p128 = 0;
}

struct Handle_14094B690
{
    void* pData;                    // 0x00
    int nCount;                     // 0x08
    int nIndex;                     // 0x0C

    Handle_14094B690() : pData(nullptr), nCount(0), nIndex(-1) {}
};

struct EntryHead_14094B690
{
    int n00;                        // 0x00
    char pad04[4];
    bool b08;                       // 0x08
    char pad09[0x0F];
    Handle_14094B690 tHandle;       // 0x18
    bool b28;                       // 0x28
    char pad29[7];
    bool b30;                       // 0x30
    char pad31[7];

    EntryHead_14094B690() : n00(0), b08(false), b28(false), b30(false) {}
};

struct Entry_14094B690 : EntryHead_14094B690
{
    Object_140932020 tObject;       // 0x38
    char pad168[0x10];
};

struct EntryTag_14094B690 {};
inline void* __cdecl operator new(size_t, void* pWhere, EntryTag_14094B690) noexcept { return pWhere; }

struct TripleArray_14094E3E0
{
    Entry_14094B690* pData;         // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCount;            // 0x0C
};

bool sub_000000014094E3E0(TripleArray_14094E3E0* pArray, unsigned int nCount);   // 0x000000014094E3E0

// Resizes the array to nSize entries: destroys the entries past the new size, or grows the storage (by half plus
// eight) and constructs the new entries. Fails when the storage cannot grow.
// 0x000000014094B690
bool sub_000000014094B690(TripleArray_14094E3E0* pArray, unsigned int nSize)
{
    unsigned int nOldSize = pArray->nSize;
    if (nSize < nOldSize)
    {
        sub_0000000140944060((Owner_140944060*)pArray->pData, nSize, nOldSize);
    }
    else if (nSize > nOldSize)
    {
        if (pArray->nCount == 0)
        {
            if (!sub_000000014094E3E0(pArray, nSize))
                return false;
        }
        else if (nSize > pArray->nCount)
        {
            unsigned int nCount = !nSize ? 8 : nSize + 8 + (nSize >> 1);
            if (nCount < nSize || !sub_000000014094E3E0(pArray, nCount))
                return false;
        }
        Entry_14094B690* pEnd = &pArray->pData[nSize];
        for (long long i = (int)(nOldSize - nSize); i < 0; ++i)
            new (&pEnd[i], EntryTag_14094B690()) Entry_14094B690;
    }
    pArray->nSize = nSize;
    return true;
}
