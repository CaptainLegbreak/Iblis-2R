struct sub_0000000140DB3490_Source
{
    virtual void Unknown000() = 0;
};

struct sub_0000000140DB3490_Buffer
{
    virtual void Unknown000() = 0;
    virtual void Unknown008() = 0;
    virtual void Unknown010() = 0;
    virtual void Unknown018() = 0;
    virtual void Unknown020() = 0;
    virtual void Unknown028() = 0;
    virtual void Unknown030() = 0;
    virtual void Unknown038() = 0;
    virtual void Unknown040() = 0;
    virtual void Unknown048() = 0;
    virtual void Unknown050() = 0;
    virtual void Unknown058() = 0;
    virtual void Unknown060() = 0;
    virtual void Unknown068() = 0;
    virtual void Unknown070() = 0;
    virtual void Unknown078() = 0;
    virtual void Unknown080() = 0;
    virtual void Unknown088() = 0;
    virtual void Unknown090() = 0;
    virtual void Unknown098() = 0;
    virtual void Unknown0A0() = 0;
    virtual void Unknown0A8() = 0;
    virtual void Unknown0B0() = 0;
    virtual void Unknown0B8() = 0;
    virtual void Unknown0C0() = 0;
    virtual void Unknown0C8() = 0;
    virtual void Unknown0D0() = 0;
    virtual void Unknown0D8() = 0;
    virtual void Unknown0E0() = 0;
    virtual void Unknown0E8() = 0;
    virtual void Unknown0F0() = 0;
    virtual void Unknown0F8() = 0;
    virtual void Unknown100() = 0;
    virtual void Unknown108() = 0;
    virtual void Unknown110() = 0;
    virtual void Unknown118() = 0;
    virtual void Unknown120() = 0;
    virtual void Unknown128() = 0;
    virtual void Unknown130() = 0;
    virtual void Unknown138() = 0;
    virtual void Unknown140() = 0;
    virtual void Unknown148() = 0;
    virtual void Unknown150() = 0;
    virtual void Unknown158() = 0;
    virtual void SetRange(unsigned int nFirst, int nMode, unsigned int nLast, int nFlags) = 0;

    unsigned char aUnknown08[0x34];
    unsigned int nCount;
};

struct sub_0000000140DB3490_View
{
    unsigned char aUnknown00[0x38];
    sub_0000000140DB3490_Buffer* pBuffer;
    unsigned char aUnknown40[0x20];
    unsigned int nStart;
    unsigned int nLength;
};

// 0x0000000140DB3490
int sub_0000000140DB3490(sub_0000000140DB3490_View* pView, unsigned int nStart, unsigned int nLength)
{
    sub_0000000140DB3490_Buffer* pBuffer = pView->pBuffer;
    if (pBuffer != nullptr && nStart < pBuffer->nCount)
    {
        unsigned int nEnd = nStart + nLength;
        if (nEnd <= pBuffer->nCount)
        {
            pView->nLength = nLength;
            pView->nStart = nStart;
            pBuffer->SetRange(nStart, 2, nEnd - 1, 2);
        }
    }
    return 0;
}
