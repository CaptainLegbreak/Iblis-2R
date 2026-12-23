struct sub_0000000140B0FB90_Line
{
    int nStart;
    int nUnused;
};

struct sub_0000000140B0FB90_Text
{
    char aUnk00[0x18];
    short nFlags;                               // 0x18
    unsigned short aInline[1];                  // 0x1A
    int nLength;                                // 0x1C
    char aUnk20[8];
    unsigned short* pHeap;                      // 0x28
    char aUnk30[0x20];
    sub_0000000140B0FB90_Line* pLines;          // 0x50
};

// 0x0000000140B0FB90
unsigned short sub_0000000140B0FB90(sub_0000000140B0FB90_Text* pText, int nLine, int nOffset)
{
    int nIndex = pText->pLines[nLine].nStart + nOffset + 1;
    int nFlags = pText->nFlags;
    unsigned int nLength = (short)nFlags >= 0 ? nFlags >> 5 : pText->nLength;
    if ((unsigned int)nIndex < nLength)
    {
        const unsigned short* pData = (nFlags & 2) ? pText->aInline : pText->pHeap;
        return pData[nIndex];
    }
    return 0xFFFF;
}
