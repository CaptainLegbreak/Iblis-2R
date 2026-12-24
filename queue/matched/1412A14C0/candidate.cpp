// iblis: std:c++17
int sub_00000001400D05A0(void* pFirst, void* pSecond, const char* szFormat, ...);   // 0x00000001400D05A0

struct StreamBuf_1412A14C0
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual long long Write(const char* pData, long long nCount);
};
struct StreamState_1412A14C0
{
    virtual ~StreamState_1412A14C0();
    StreamBuf_1412A14C0* pBuf;
    int nState;
    void SetState(int nFlags) { nState |= nFlags; }
};
struct OutStream_1412A14C0 : virtual StreamState_1412A14C0
{
};

// 0x00000001412A14C0
OutStream_1412A14C0* sub_00000001412A14C0(OutStream_1412A14C0* pStream, unsigned char nValue)
{
    char szBuffer[0x18];
    long long nLength = sub_00000001400D05A0(szBuffer, (void*)0x18, "%u", nValue);
    if (nLength > 0)
    {
        if (!pStream->nState)
        {
            if (pStream->pBuf->Write(szBuffer, nLength) != nLength)
                pStream->SetState(1);
        }
        else
            pStream->SetState(1);
    }
    return pStream;
}
