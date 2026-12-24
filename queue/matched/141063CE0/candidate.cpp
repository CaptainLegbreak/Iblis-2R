// iblis: std:c++17
int sub_00000001400D05A0(void* pFirst, void* pSecond, const char* szFormat, ...);   // 0x00000001400D05A0

struct StreamBuf_141063CE0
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
struct StreamState_141063CE0
{
    virtual ~StreamState_141063CE0();
    StreamBuf_141063CE0* pBuf;
    int nState;
    void SetState(int nFlags) { nState |= nFlags; }
};
struct OutStream_141063CE0 : virtual StreamState_141063CE0
{
};

// 0x0000000141063CE0
OutStream_141063CE0* sub_0000000141063CE0(OutStream_141063CE0* pStream, unsigned long long nValue)
{
    char szBuffer[0x18];
    long long nLength = sub_00000001400D05A0(szBuffer, (void*)0x18, "%p", nValue);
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
