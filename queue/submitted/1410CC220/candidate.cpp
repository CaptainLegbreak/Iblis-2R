// Finds where an attachment slot's data sits. Slots 0-5 are packed: present slots are flagged in a mask and stored
// in slot order, so the index is the number of present slots below it (slot 0 never takes room). Other slots are
// looked up in the overflow list by the id in each entry's top 24 bits. Missing slots give the invalid index.
extern int g_0000000141D38140;   // 0x0000000141D38140

struct Index_00000001410CC220
{
    int nValue;

    Index_00000001410CC220() {}
    Index_00000001410CC220(int nIndex) : nValue(nIndex) {}
};

struct List_00000001410CC220
{
    unsigned int nCount;                // 0x00  top bit: pHeap holds the entries
    unsigned int nPad04;
    union
    {
        unsigned int* pHeap;            // 0x08
        unsigned char aInline[0x28];    // 0x08
    };

    unsigned int* Data()
    {
        if (nCount & 0x80000000)
            return pHeap;
        return reinterpret_cast<unsigned int*>((reinterpret_cast<unsigned long long>(aInline) + 3) & ~3ull);
    }
};

struct Slots_00000001410CC220
{
    List_00000001410CC220 tOverflow;    // 0x00
    unsigned int nUnknown30;            // 0x30
    unsigned int nPackedMask;           // 0x34

    Index_00000001410CC220 sub_00000001410CC220(unsigned int nSlot);

    // Index of a packed slot 0-5: the count of present packed slots below it, slot 0 excluded.
    __forceinline Index_00000001410CC220 PackedIndex(unsigned int nSlot)
    {
        unsigned int nBit = 1u << nSlot;
        if (!(nPackedMask & nBit))
            return Index_00000001410CC220(g_0000000141D38140);
        unsigned int nBits = (nBit - 1) & nPackedMask & 0x3E;
        nBits = (nBits & 0x55555555) + ((nBits >> 1) & 0x55555555);
        nBits = (nBits & 0x33333333) + ((nBits >> 2) & 0x33333333);
        nBits = (nBits & 0x0F0F0F0F) + (nBits >> 4);
        return Index_00000001410CC220(nBits);
    }

    // Index of an overflow slot: its position in the list.
    __forceinline Index_00000001410CC220 OverflowIndex(unsigned int nSlot)
    {
        for (unsigned int i = 0; i < (tOverflow.nCount & 0x7FFFFFFF); ++i)
        {
            if ((tOverflow.Data()[i] >> 8) == nSlot)
                return Index_00000001410CC220(i);
        }
        return Index_00000001410CC220(g_0000000141D38140);
    }
};

// 0x00000001410CC220
Index_00000001410CC220 Slots_00000001410CC220::sub_00000001410CC220(unsigned int nSlot)
{
    if (nSlot < 6)
        return PackedIndex(nSlot);
    return OverflowIndex(nSlot);
}
