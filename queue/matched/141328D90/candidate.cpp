// iblis: std:c++17
int sub_00000001400E7CB0(void* pFirst, void* pSecond, const char* szFormat, ...);   // 0x00000001400E7CB0

struct StreamBuf_141328D90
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
struct StreamState_141328D90
{
    virtual ~StreamState_141328D90();
    StreamBuf_141328D90* pBuf;
    int nState;
    void SetState(int nFlags) { nState |= nFlags; }
};
struct OutStream_141328D90 : virtual StreamState_141328D90
{
};

inline void Put(OutStream_141328D90* pStream, const char* szBuffer, long long nLength)
{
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
}

struct Setting_141328D90
{
    char unk0x000[0x178];
    double fValue;                          // 0x178
    double fDefault;                        // 0x180
};
struct Context_141328D90
{
    void* pVtbl;                            // 0x00
    Setting_141328D90* pSetting;            // 0x08
};

// Writes a setting's current value (or its default) to the stream.
// 0x0000000141328D90
void sub_0000000141328D90(const Context_141328D90* pContext, OutStream_141328D90* pStream, const bool* pShort, const bool* pCurrent)
{
    const Setting_141328D90* pSetting = pContext->pSetting;
    double fValue = pSetting->fDefault;
    if (*pCurrent)
        fValue = pSetting->fValue;
    char szBuffer[0x18];
    if (*pShort)
        Put(pStream, szBuffer, sub_00000001400E7CB0(szBuffer, (void*)0x18, "%g", fValue));
    else
        Put(pStream, szBuffer, sub_00000001400E7CB0(szBuffer, (void*)0x18, "%g", fValue));
}
