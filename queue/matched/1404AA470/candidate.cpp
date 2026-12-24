struct Ring_1404AA470
{
    unsigned long long nHead;
};

struct Cursor_1404AA470
{
    Ring_1404AA470* pRing;
    unsigned long long nIndex;
};

// 0x00000001404AA470
Cursor_1404AA470 sub_00000001404AA470(const Cursor_1404AA470* pCursor, unsigned long long nOffset)
{
    Cursor_1404AA470 tResult;
    tResult.pRing = pCursor->pRing;
    unsigned long long nIndex = pCursor->nIndex;
    if (nIndex < pCursor->pRing->nHead)
        nIndex += 0x201;
    tResult.nIndex = (nOffset + 0x201 + nIndex) % 0x201;
    return tResult;
}
