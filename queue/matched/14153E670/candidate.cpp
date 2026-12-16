struct Entry_000000014153E670
{
    unsigned char bActive;          // 0x00
    char unk0x01;
    unsigned short nFirst;          // 0x02
    unsigned short nSecond;         // 0x04
};

Entry_000000014153E670* sub_000000014153FB00(void* pOwner, int nFlags);   // 0x000000014153FB00
// iblis: differs this caller reads the entry's header (flag byte and two words) rather than its value at 0x64
bool sub_000000014153FB30(unsigned short nFirst, unsigned short nSecond);   // 0x000000014153FB30
int sub_000000014153E6F0(Entry_000000014153E670* pEntry, int bMode);   // 0x000000014153E6F0

// Looks up the owner's entry; fails with 0x8001002D when there is none, else runs 0x14153E6F0 on an active, valid
// entry (mode 0 when flag 4 is set, otherwise 1) and returns its result, or 0.
// 0x000000014153E670
int sub_000000014153E670(void* pOwner, unsigned char nFlags)
{
    int nResult = 0;
    Entry_000000014153E670* pEntry = sub_000000014153FB00(pOwner, 0);
    if (!pEntry)
        return 0x8001002D;
    if (pEntry->bActive != 0 && sub_000000014153FB30(pEntry->nFirst, pEntry->nSecond))
    {
        if (nFlags & 4)
            nResult = sub_000000014153E6F0(pEntry, 0);
        else
            nResult = sub_000000014153E6F0(pEntry, 1);
    }
    return nResult;
}
