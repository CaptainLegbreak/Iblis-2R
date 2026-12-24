// iblis: std:c++17
int sub_00000001400D05A0(void* pFirst, void* pSecond, const char* szFormat, ...);   // 0x00000001400D05A0

struct StreamBuf_1412A27E0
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
struct StreamState_1412A27E0
{
    virtual ~StreamState_1412A27E0();
    StreamBuf_1412A27E0* pBuf;
    int nState;
    void SetState(int nFlags) { nState |= nFlags; }
};
struct OutStream_1412A27E0 : virtual StreamState_1412A27E0
{
};

inline void Put(OutStream_1412A27E0* pStream, const char* szBuffer, long long nLength)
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

struct Setting_1412A27E0
{
    char unk0x000[0x178];
    double fValue;                          // 0x178
    double fDefault;                        // 0x180
};
struct Context_1412A27E0
{
    void* pVtbl;                            // 0x00
    Setting_1412A27E0* pSetting;            // 0x08
};

// Writes a setting's current value (or its default) to the stream.
// 0x00000001412A27E0
void sub_00000001412A27E0(const Context_1412A27E0* pContext, OutStream_1412A27E0* pStream, const bool* pShort, const bool* pCurrent)
{
    const Setting_1412A27E0* pSetting = pContext->pSetting;
    double fValue = pSetting->fDefault;
    if (*pCurrent)
        fValue = pSetting->fValue;
    char szBuffer[0x18];
    if (*pShort)
        Put(pStream, szBuffer, sub_00000001400D05A0(szBuffer, (void*)0x18, "%g", fValue));
    else
        Put(pStream, szBuffer, sub_00000001400D05A0(szBuffer, (void*)0x18, "%g", fValue));
}
