// A view of slot 3 of an attachment set: where its data sits in the owner's buffer and how big it is. Empty when
// the slot is not present, the owner has no count, or the slot's entry is not a complete one.
extern int g_0000000141D38140;   // 0x0000000141D38140

struct Placement_1410CC2F0
{
    unsigned int nOffset;               // 0x00
    unsigned int nSize;                 // 0x04
};

struct List_1410621B0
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

struct Slots_1410621B0
{
    List_1410621B0 tOverflow;           // 0x00
    unsigned int nUnknown30;            // 0x30
    unsigned int nPackedMask;           // 0x34
};

void sub_00000001410CC2F0(Slots_1410621B0* pSlots, Placement_1410CC2F0* pOut, unsigned int nIndex);   // 0x00000001410CC2F0
// iblis: differs the slot set and the placement record, spelled here with only what this unit reads

struct Entry_1410621B0
{
    unsigned int nKind : 2;
    unsigned int nFlags : 3;
    unsigned int nRest : 27;
};

struct View_1410621B0
{
    char* pData;                        // 0x00
    int nCount;                         // 0x08
    unsigned int nSize;                 // 0x0C

    View_1410621B0() : pData(nullptr), nCount(0), nSize(0) {}
    View_1410621B0(char* p, int n, unsigned int nBytes)
    {
        nSize = nBytes;
        pData = p;
        nCount = n;
    }
};

inline unsigned int PopCount_1410621B0(unsigned int n)
{
    n = (n & 0x55555555) + ((n >> 1) & 0x55555555);
    n = (n & 0x33333333) + ((n >> 2) & 0x33333333);
    n = (n & 0x0F0F0F0F) + ((n >> 4) & 0x0F0F0F0F);
    n += n >> 8;
    n += n >> 16;
    return n & 0xFF;
}

struct Owner_1410621B0
{
    unsigned long long nBuffer;         // 0x00  buffer address, low 4 bits are flags
    Slots_1410621B0 tSlots;             // 0x08
    View_1410621B0 GetSlot4();
};

// 0x00000001410621B0
View_1410621B0 Owner_1410621B0::GetSlot4()
{
    unsigned int nMask = tSlots.nPackedMask;
    if (nMask & 0x10)
    {
        unsigned int nIndex = PopCount_1410621B0(nMask & 0xE);
        if (nIndex != (unsigned int)g_0000000141D38140)
        {
            int nCount = *reinterpret_cast<int*>(reinterpret_cast<char*>(this) + 0x34);
            char* pData = nullptr;
            unsigned int nSize = 0;
            Entry_1410621B0 tEntry;
            if (nCount && (tEntry = reinterpret_cast<Entry_1410621B0*>(tSlots.tOverflow.Data())[nIndex], tEntry.nKind == 3 && tEntry.nFlags == 7))
            {
                Placement_1410CC2F0 tPlacement;
                sub_00000001410CC2F0(&tSlots, &tPlacement, nIndex);
                pData = reinterpret_cast<char*>(nBuffer & ~0xFull) + tPlacement.nOffset;
                nSize = tPlacement.nSize;
            }
            else
            {
                nCount = 0;
            }
            return View_1410621B0(pData, nCount, nSize);
        }
    }
    return View_1410621B0();
}
