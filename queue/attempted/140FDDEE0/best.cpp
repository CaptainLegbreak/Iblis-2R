// A view of slot 3 of an attachment set: where its data sits in the owner's buffer and how big it is. Empty when
// the slot is not present, the owner has no count, or the slot's entry is not a complete one.
extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Placement_141048020
{
    unsigned int nOffset;               // 0x00
    unsigned int nSize;                 // 0x04
};

struct List_140FDDEE0
{
    int nCount;                         // 0x00  negative: pHeap holds the entries
    unsigned int nPad04;
    union
    {
        unsigned int* pHeap;            // 0x08
        unsigned char aInline[0x28];    // 0x08
    };

    unsigned int* Data()
    {
        if (nCount < 0)
            return pHeap;
        return reinterpret_cast<unsigned int*>((reinterpret_cast<unsigned long long>(aInline) + 3) & ~3ull);
    }
};

struct Slots_140FDDEE0
{
    List_140FDDEE0 tOverflow;           // 0x00
    unsigned int nUnknown30;            // 0x30
    unsigned int nPackedMask;           // 0x34
};

void sub_0000000141048020(Slots_140FDDEE0* pSlots, Placement_141048020* pOut, unsigned int nIndex);   // 0x0000000141048020
// iblis: differs the slot set and the placement record, spelled here with only what this unit reads

struct Entry_140FDDEE0
{
    unsigned int nKind : 2;
    unsigned int nFlags : 3;
    unsigned int nRest : 27;
};

struct View_140FDDEE0
{
    char* pData;                        // 0x00
    int nCount;                         // 0x08
    unsigned int nSize;                 // 0x0C

    View_140FDDEE0() : pData(nullptr), nCount(0), nSize(0) {}
    View_140FDDEE0(char* p, int n, unsigned int nBytes)
    {
        nSize = nBytes;
        pData = p;
        nCount = n;
    }
};

inline unsigned int PopCount_140FDDEE0(unsigned int n)
{
    n = (n & 0x55555555) + ((n >> 1) & 0x55555555);
    n = (n & 0x33333333) + ((n >> 2) & 0x33333333);
    n = (n & 0x0F0F0F0F) + ((n >> 4) & 0x0F0F0F0F);
    n += n >> 8;
    n += n >> 16;
    return n & 0xFF;
}

struct Owner_140FDDEE0
{
    unsigned long long nBuffer;         // 0x00  buffer address, low 4 bits are flags
    Slots_140FDDEE0 tSlots;             // 0x08
    View_140FDDEE0 GetSlot4();
};

// 0x0000000140FDDEE0
View_140FDDEE0 Owner_140FDDEE0::GetSlot4()
{
    unsigned int nMask = tSlots.nPackedMask;
    if (nMask & 0x10)
    {
        unsigned int nIndex = PopCount_140FDDEE0(nMask & 0xE);
        if (nIndex != (unsigned int)g_0000000141C48F60)
        {
            int nCount = *reinterpret_cast<int*>(reinterpret_cast<char*>(this) + 0x34);
            char* pData = nullptr;
            unsigned int nSize = 0;
            Entry_140FDDEE0 tEntry;
            if (nCount && (tEntry = reinterpret_cast<Entry_140FDDEE0*>(tSlots.tOverflow.Data())[nIndex], tEntry.nKind == 3 && tEntry.nFlags == 7))
            {
                Placement_141048020 tPlacement;
                sub_0000000141048020(&tSlots, &tPlacement, nIndex);
                pData = reinterpret_cast<char*>(nBuffer & ~0xFull) + tPlacement.nOffset;
                nSize = tPlacement.nSize;
            }
            else
            {
                nCount = 0;
            }
            return View_140FDDEE0(pData, nCount, nSize);
        }
    }
    return View_140FDDEE0();
}
