struct Stream_140790D50;

struct StreamVtbl_140790D50
{
    void* pSlot00;
    unsigned long long (*Read)(Stream_140790D50* pThis, void* pBuffer, unsigned long long nSize);   // 0x08
    void (*Seek)(Stream_140790D50* pThis, long long nOffset, int nOrigin);                          // 0x10
    long long (*Tell)(Stream_140790D50* pThis);                                                     // 0x18
};

struct Stream_140790D50
{
    const StreamVtbl_140790D50* pVtbl;
};

struct Reader_140790D50
{
    void* _unk00[2];                // 0x00
    Stream_140790D50 tStream;       // 0x10
};

// 0x0000000140790D50
bool sub_0000000140790D50(Reader_140790D50* pThis, void* pBuffer, unsigned int nSize)
{
    Stream_140790D50* pStream = &pThis->tStream;
    long long nPosition = pStream->pVtbl->Tell(pStream);
    if (nPosition)
        pStream->pVtbl->Seek(pStream, 0, 0);
    unsigned long long (*pfnRead)(Stream_140790D50*, void*, unsigned long long) = pStream->pVtbl->Read;
    if (pfnRead(pStream, pBuffer, nSize) != nSize)
        return false;
    if (nPosition)
        pStream->pVtbl->Seek(pStream, nPosition, 0);
    return true;
}
