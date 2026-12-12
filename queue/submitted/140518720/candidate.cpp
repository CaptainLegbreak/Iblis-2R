struct Ring_140518720
{
    unsigned long long nHead;
};

struct Cursor_140518720
{
    Ring_140518720* pRing;
    unsigned long long nIndex;
};

// 0x0000000140518720
Cursor_140518720 sub_0000000140518720(const Cursor_140518720* pCursor, unsigned long long nOffset)
{
    Cursor_140518720 tResult;
    tResult.pRing = pCursor->pRing;
    unsigned long long nIndex = pCursor->nIndex;
    if (nIndex < pCursor->pRing->nHead)
        nIndex += 0x201;
    tResult.nIndex = (nOffset + 0x201 + nIndex) % 0x201;
    return tResult;
}
