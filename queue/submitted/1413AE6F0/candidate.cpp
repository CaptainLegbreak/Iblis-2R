struct Sink_00000001413AE6F0
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual int Write(const void* pData, unsigned long long nSize);   // 0x30
};

struct Stream_00000001413AE6F0
{
    char _pad00[0x08];
    unsigned char nMode;                    // 0x08
    char _pad09[0x07];
    Sink_00000001413AE6F0* pSink;           // 0x10
    char _pad18[0x30];
    bool bPassThrough;                      // 0x48
};

// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) bool sub_00000001413AEDE0(Stream_00000001413AE6F0* pThis, const void** ppData, unsigned long long* pnSize);   // 0x00000001413AEDE0
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) bool sub_00000001413AF390(Stream_00000001413AE6F0* pThis, const void** ppData, unsigned long long* pnSize);   // 0x00000001413AF390

// Runs the data through the stream's current mode (two modes may consume it), then hands what is left to the sink.
// 0x00000001413AE6F0
int sub_00000001413AE6F0(Stream_00000001413AE6F0* pThis, const void* pData, unsigned long long nSize)
{
    if (!pThis->bPassThrough)
    {
        switch (pThis->nMode)
        {
        case 1:
            if (!sub_00000001413AEDE0(pThis, &pData, &nSize))
                return 1;
            break;
        case 2:
            if (!sub_00000001413AF390(pThis, &pData, &nSize))
                return 1;
            break;
        }
        if (!pThis->bPassThrough)
            return 0;
    }
    if (nSize)
        return pThis->pSink->Write(pData, nSize);
    return 0;
}
