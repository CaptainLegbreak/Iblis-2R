struct IMessage_1413E4800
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
    virtual void SerializeWithCachedSizes(void* pOutput);                       // 0x48
    virtual unsigned char* SerializeWithCachedSizesToArray(unsigned char* pTarget);   // 0x50
    virtual int GetCachedSize();                                                // 0x58
};

void sub_0000000140A6BA30(void* pOutput, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6B840(void* pOutput, void* pData, int nSize);   // 0x0000000140A6B840

// The coded output stream (only the direct buffer).
struct CodedOutputStream_1413E4800
{
    void* pVtbl;                            // 0x00
    unsigned char* pBuffer;                 // 0x08
    int nBufferSize;                        // 0x10

    unsigned char* GetDirectBufferForNBytesAndAdvance(int nSize)
    {
        if (nBufferSize < nSize)
            return 0;
        unsigned char* pResult = pBuffer;
        nBufferSize -= nSize;
        pBuffer += nSize;
        return pResult;
    }
};

struct Message_1413E4800
{
    void* pVtbl;                 // 0x00
    void* pUnknownData;          // 0x08
    int nUnknownSize;            // 0x10
    unsigned char aPad14[0x1C];  // 0x14
    unsigned int nHasBits;       // 0x30
    unsigned int nPad34;         // 0x34
    IMessage_1413E4800* pSub;    // 0x38

    bool HasBit(int nIndex) const
    {
        return (nHasBits >> nIndex) & 1;
    }

    void SerializeWithCachedSizes(CodedOutputStream_1413E4800* pOutput);
};

extern Message_1413E4800* g_0000000141E10798;   // 0x0000000141E10798
// iblis: differs default instance pointer; field read needs this message type

// SerializeWithCachedSizes (lite): the sub-message as field 1, straight into the output buffer when it fits,
// then the unknown-field bytes.
// 0x00000001413E4800
void Message_1413E4800::SerializeWithCachedSizes(CodedOutputStream_1413E4800* pOutput)
{
    if (HasBit(0))
    {
        IMessage_1413E4800* pMessage = pSub ? pSub : g_0000000141E10798->pSub;
        sub_0000000140A6BA30(pOutput, 0xA);
        const int nSize = pMessage->GetCachedSize();
        sub_0000000140A6BA30(pOutput, nSize);
        unsigned char* pTarget = pOutput->GetDirectBufferForNBytesAndAdvance(nSize);
        if (pTarget != 0)
            pMessage->SerializeWithCachedSizesToArray(pTarget);
        else
            pMessage->SerializeWithCachedSizes(pOutput);
    }
    sub_0000000140A6B840(pOutput, pUnknownData, nUnknownSize);
}
