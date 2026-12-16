struct Streambuf_1410E7FB0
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
    virtual long long Write(const char* pText, long long nCount);
};

struct Ios_1410E7FB0
{
    void* pUnknown00;                   // 0x00
    Streambuf_1410E7FB0* pBuf;          // 0x08
    int nState;                         // 0x10
};

struct Stream_1410E7FB0 : virtual Ios_1410E7FB0
{
    Stream_1410E7FB0* sub_00000001410E7FB0(const void* pValue);
};

int sub_00000001400E7CB0(void* pFirst, void* pSecond, const char* szFormat, ...);   // 0x00000001400E7CB0

// Writes the pointer as "%p".
// 0x00000001410E7FB0
Stream_1410E7FB0* Stream_1410E7FB0::sub_00000001410E7FB0(const void* pValue)
{
    char szText[0x18];
    long long nCount = sub_00000001400E7CB0(szText, reinterpret_cast<void*>(sizeof(szText)), "%p", pValue);
    if (nCount > 0)
    {
        if (!nState)
        {
            if (pBuf->Write(szText, nCount) != nCount)
                nState |= 1;
        }
        else
            nState |= 1;
    }
    return this;
}
