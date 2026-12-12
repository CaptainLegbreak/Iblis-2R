// Steps an index to the next nonzero entry of a 256-entry table and returns that entry, or 0 when none is left.
struct sub_00000001409DB7B0_Table
{
    char unk0x00[0x18];
    unsigned short* pEntries;   // +0x18
};

// 0x00000001409DB7B0
unsigned short sub_00000001409DB7B0(sub_00000001409DB7B0_Table* pThis, unsigned int* pIndex)
{
    unsigned int nIndex = *pIndex;
    *pIndex = 0;
    if (nIndex >= 0xFF)
        return 0;
    unsigned short nEntry = 0;
    for (unsigned int i = nIndex + 1; i < 0x100; ++i)
    {
        nEntry = pThis->pEntries[i];
        if (nEntry)
        {
            *pIndex = i;
            return nEntry;
        }
    }
    return nEntry;
}
