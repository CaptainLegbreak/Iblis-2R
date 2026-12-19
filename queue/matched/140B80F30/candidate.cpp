// curl's dynamic buffer.
struct DynBuf_140B80660
{
    char* pBuffer;                  // 0x00
    unsigned long long nLength;     // 0x08
    unsigned long long nAllocated;  // 0x10
    unsigned long long nTooBig;     // 0x18
};
int sub_0000000140B80660(DynBuf_140B80660* s, const unsigned char* pMem, unsigned long long nLen);   // 0x0000000140B80660

// curl's Curl_dyn_init, inlined.
inline void DynInit_140B80F30(DynBuf_140B80660* s, unsigned long long nTooBig)
{
    s->pBuffer = nullptr;
    s->nLength = 0;
    s->nAllocated = 0;
    s->nTooBig = nTooBig;
}

// One keyed buffer.
struct Entry_140B80F30
{
    DynBuf_140B80660 tBuf;          // 0x00
    int nKey;                       // 0x20
};

// curl's UrlState, from the pause buffers on.
struct State_140B80F30
{
    char pad00[0x80];
    Entry_140B80F30 aEntries[3];    // 0x80
    unsigned int nCount;            // 0xF8
};

struct Request_140B80F30
{
    char pad00[0x14];
    unsigned int nKeepOn;           // 0x14
};

struct Owner_140B80F30
{
    char pad000[0x150];
    Request_140B80F30 tReq;         // 0x150
    char pad168[0xCC0 - 0x168];
    State_140B80F30 tState;         // 0xCC0
};

// curl's pausewrite: appends the bytes to the pause buffer for their type, starting one if the type has none;
// 27 (out of memory) on failure, otherwise the receive-paused flag (0x10) is set and 0 returned.
// 0x0000000140B80F30
int sub_0000000140B80F30(Owner_140B80F30* pOwner, int nKey, const unsigned char* pMem, unsigned long long nLen)
{
    Request_140B80F30* k = &pOwner->tReq;
    State_140B80F30* s = &pOwner->tState;
    unsigned int i;
    bool bNewType = true;
    if (s->nCount)
    {
        for (i = 0; i < s->nCount; ++i)
        {
            if (s->aEntries[i].nKey == nKey)
            {
                bNewType = false;
                break;
            }
        }
    }
    else
        i = 0;
    if (bNewType)
    {
        DynInit_140B80F30(&s->aEntries[i].tBuf, 0x4000000);
        s->aEntries[i].nKey = nKey;
        if (bNewType)
            s->nCount++;
    }
    if (sub_0000000140B80660(&s->aEntries[i].tBuf, pMem, nLen))
        return 27;
    k->nKeepOn |= 0x10;
    return 0;
}
