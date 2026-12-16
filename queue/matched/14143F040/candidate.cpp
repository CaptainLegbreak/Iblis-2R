struct Streambuf_14143F040
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual long long Write(const wchar_t* pText, long long nCount);
};

struct Ios_14143F040
{
    void* pUnknown00;                   // 0x00
    Streambuf_14143F040* pBuf;          // 0x08
    int nState;                         // 0x10
};

struct Stream_14143F040 : virtual Ios_14143F040
{
};

// 0x000000014143F040
Stream_14143F040* sub_000000014143F040(Stream_14143F040* pStream, const wchar_t* pText)
{
    if (*pText)
    {
        long long nCount = -1;
        do
            ++nCount;
        while (pText[nCount]);
        if (nCount > 0)
        {
            if (!pStream->nState)
            {
                if (pStream->pBuf->Write(pText, nCount) != nCount)
                    pStream->nState |= 1;
            }
            else
                pStream->nState |= 1;
        }
    }
    return pStream;
}
