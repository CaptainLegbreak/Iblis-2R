struct Streambuf_1413B01B0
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

struct Ios_1413B01B0
{
    void* pUnknown00;                   // 0x00
    Streambuf_1413B01B0* pBuf;          // 0x08
    int nState;                         // 0x10
};

struct Stream_1413B01B0 : virtual Ios_1413B01B0
{
};

// 0x00000001413B01B0
Stream_1413B01B0* sub_00000001413B01B0(Stream_1413B01B0* pStream, const wchar_t* pText)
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
