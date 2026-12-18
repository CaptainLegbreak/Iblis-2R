// 0x0000000141A84D20  (D2R-only)
// Recomputes the total at +0x34: the base at +0x10, plus one more than 0x141B0B580's count of the list at +0x38
// when the list is in use (flag 1 of +0x30). Written from the disassembly.

struct Object141A84D20
{
    unsigned char pad00[0x10];
    int nBase;                                         // +0x10
    unsigned char pad14[0x30 - 0x14];
    unsigned int nFlags;                               // +0x30
    int nTotal;                                        // +0x34
    void* pList;                                       // +0x38

    void sub_0000000141A84D20();
};

int sub_0000000141B0B580(void* pList);   // 0x0000000141B0B580

// 0x0000000141A84D20
void Object141A84D20::sub_0000000141A84D20()
{
    int nCount = 0;
    const unsigned int nCurrentFlags = nFlags;
    if ((unsigned char)nCurrentFlags && (nCurrentFlags & 1))
        nCount = sub_0000000141B0B580(pList) + 1;

    nTotal = nCount + nBase;
}
