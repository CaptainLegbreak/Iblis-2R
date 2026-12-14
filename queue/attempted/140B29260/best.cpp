// Moves the stream position: from the start, from the current position, or from the end (asking the underlying
// stream for its size; the position is left alone when that fails). Returns the new position.
struct IStream_140B29260
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool GetSize(long long* pSize);   // 0x20
};

struct Reader_140B29260
{
    void* pVtbl;                            // 0x00
    IStream_140B29260* pStream;             // 0x08
    char pad10[0x18 - 0x10];
    long long nPosition;                    // 0x18
};

// 0x0000000140B29260
long long sub_0000000140B29260(Reader_140B29260* pThis, long long nOffset, int nOrigin)
{
    if (nOrigin == 0)
    {
        pThis->nPosition = nOffset;
        return nOffset;
    }
    if (nOrigin == 1)
    {
        pThis->nPosition += nOffset;
        return pThis->nPosition;
    }
    if (nOrigin == 2)
    {
        unsigned long long nSize;
        if (!pThis->pStream->GetSize((long long*)&nSize))
            return pThis->nPosition;
        long long nPosition = nSize + nOffset;
        pThis->nPosition = nPosition;
        return nPosition;
    }
    return pThis->nPosition;
}
