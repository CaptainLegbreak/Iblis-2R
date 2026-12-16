struct Stream_140801E70;

struct StreamVtbl_140801E70
{
    void* pSlot00;
    unsigned long long (*Read)(Stream_140801E70* pThis, void* pBuffer, unsigned long long nSize);   // 0x08
    void (*Seek)(Stream_140801E70* pThis, long long nOffset, int nOrigin);                          // 0x10
    long long (*Tell)(Stream_140801E70* pThis);                                                     // 0x18
};

struct Stream_140801E70
{
    const StreamVtbl_140801E70* pVtbl;
};

struct Reader_140801E70
{
    void* _unk00[2];                // 0x00
    Stream_140801E70 tStream;       // 0x10
};

// 0x0000000140801E70
bool sub_0000000140801E70(Reader_140801E70* pThis, void* pBuffer, unsigned int nSize)
{
    Stream_140801E70* pStream = &pThis->tStream;
    long long nPosition = pStream->pVtbl->Tell(pStream);
    if (nPosition)
        pStream->pVtbl->Seek(pStream, 0, 0);
    unsigned long long (*pfnRead)(Stream_140801E70*, void*, unsigned long long) = pStream->pVtbl->Read;
    if (pfnRead(pStream, pBuffer, nSize) != nSize)
        return false;
    if (nPosition)
        pStream->pVtbl->Seek(pStream, nPosition, 0);
    return true;
}
