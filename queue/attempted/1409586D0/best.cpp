// A pointer, a length and a kind, 16 bytes.
struct Span_1409586D0
{
    char* pData;           // 0x00
    unsigned int nSize;    // 0x08
    unsigned int nKind;    // 0x0C

    Span_1409586D0() {}
    Span_1409586D0(char* pNewData, unsigned int nNewSize, unsigned int nNewKind) : pData(pNewData), nSize(nNewSize), nKind(nNewKind) {}
};

struct Out_1409586D0
{
    Span_1409586D0 tFirst;     // 0x00
    char pad10[0x18];
    Span_1409586D0 tSecond;    // 0x28
};

struct Buffer_1409586D0
{
    void* p00;
    char* pBase;               // 0x08
};

struct Writer_1409586D0
{
    char pad000[0x28];
    Span_1409586D0 tCurrent;   // 0x28
    char pad038[0x28];
    char* pHeader;             // 0x60
    unsigned int nHeader;      // 0x68
    char pad06C[4];
    char* pBody;               // 0x70
    unsigned int nBody;        // 0x78
    char pad07C[0x194 - 0x7C];
    unsigned int nAvailable;   // 0x194
    unsigned int nOffset;      // 0x198
    char pad19C[4];
    Buffer_1409586D0* pBuffer; // 0x1A0

    Span_1409586D0 FreeSpan()
    {
        return Span_1409586D0(pBuffer->pBase + nOffset, nAvailable, 0x40);
    }

    bool sub_00000001409586D0(void* pSource, void* pArg, Out_1409586D0* pOut, void* pExtra);
    bool sub_0000000140958790(void* pSource, void* pArg, Out_1409586D0* pOut);   // 0x0000000140958790
    bool sub_00000001409588D0(void* pSource, void* pExtra);                      // 0x00000001409588D0
};

// Describes the free part of the buffer to the caller, writes the header, then the body; false when any step fails.
// 0x00000001409586D0
bool Writer_1409586D0::sub_00000001409586D0(void* pSource, void* pArg, Out_1409586D0* pOut, void* pExtra)
{
    if (!pOut)
        return false;
    pOut->tFirst = FreeSpan();
    if (!sub_0000000140958790(pSource, pArg, pOut))
        return false;
    pOut->tSecond.pData = pHeader;
    pOut->tSecond.nSize = nHeader;
    pOut->tSecond.nKind = 0x18;
    if (!sub_00000001409588D0(pSource, pExtra))
        return false;
    tCurrent.pData = pBody;
    tCurrent.nSize = nBody;
    tCurrent.nKind = 0x18;
    return true;
}
