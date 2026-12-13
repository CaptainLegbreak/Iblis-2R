struct StreamBuf_1410E8510
{
    struct Vtbl
    {
        void* apSlots[11];
        int (*pfnOverflow)(StreamBuf_1410E8510* pThis, int nChar);   // 0x58
    };
    Vtbl* pVtbl;                            // 0x00
    char unk0x08[0x28 - 0x08];
    char* pPut;                             // 0x28
    char* pPutEnd;                          // 0x30
};
struct StreamBase_1410E8510
{
    char unk0x00[0x08];
    StreamBuf_1410E8510* pBuf;              // 0x08
    int nState;                             // 0x10
};
struct Stream_1410E8510
{
    const int* pVbTable;                    // 0x00  [1]: offset of the virtual base
};
inline StreamBase_1410E8510* GetStreamBase(Stream_1410E8510* pStream)
{
    return (StreamBase_1410E8510*)((char*)pStream + pStream->pVbTable[1]);
}
inline int PutChar(StreamBuf_1410E8510* pBuf, char nChar)
{
    const int nInt = (unsigned char)nChar;
    if (pBuf->pPut == pBuf->pPutEnd)
        return pBuf->pVtbl->pfnOverflow(pBuf, nInt);
    char* pPut = pBuf->pPut;
    *pPut = nChar;
    ++pBuf->pPut;
    return nInt;
}
// Writes one character to the stream (put): through the buffer when there is room, else its overflow; a failed write
// or a stream already in error sets the fail bit.
// 0x00000001410E8510
Stream_1410E8510* sub_00000001410E8510(Stream_1410E8510* pStream, char nChar)
{
    StreamBase_1410E8510* pBase = GetStreamBase(pStream);
    if (pBase->nState == 0)
    {
        if (PutChar(pBase->pBuf, nChar) == -1)
            GetStreamBase(pStream)->nState |= 1;
        return pStream;
    }
    pBase->nState |= 1;
    return pStream;
}
