void sub_0000000140A6BA30(void* pOutput, int nValue);   // 0x0000000140A6BA30

struct CodedOutput_1411CE910
{
    void* p00;
    unsigned char* pBuffer;                 // 0x08
    int nBufferSize;                        // 0x10

    unsigned char* GetDirectBufferForNBytesAndAdvance(int nSize)
    {
        if (nBufferSize < nSize)
            return nullptr;
        unsigned char* pResult = pBuffer;
        nBufferSize -= nSize;
        pBuffer += nSize;
        return pResult;
    }
};

struct IMessage_1411CE910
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
    virtual void SerializeWithCachedSizes(CodedOutput_1411CE910* pOutput) const;
    virtual unsigned char* SerializeWithCachedSizesToArray(unsigned char* pTarget) const;
    virtual int GetCachedSize() const;
};

inline void WriteMessage_1411CE910(int nField, const IMessage_1411CE910* pValue, CodedOutput_1411CE910* pOutput)
{
    sub_0000000140A6BA30(pOutput, (nField << 3) | 2);
    const int nSize = pValue->GetCachedSize();
    sub_0000000140A6BA30(pOutput, nSize);
    unsigned char* pTarget = pOutput->GetDirectBufferForNBytesAndAdvance(nSize);
    if (pTarget)
        pValue->SerializeWithCachedSizesToArray(pTarget);
    else
        pValue->SerializeWithCachedSizes(pOutput);
}

struct UnknownNode_1411CE910
{
    void* p0;
    void* pData;   // 0x08
};

struct UnknownRef_1411CE910
{
    UnknownNode_1411CE910* pNode;
    void Forward(void* pOutput);   // 0x0000000140A6CB10
};

struct Message_1411CE910
{
    void* pVtbl;
    UnknownRef_1411CE910 tUnknown;              // 0x08
    unsigned int nHasBits;                 // 0x10
    const IMessage_1411CE910* pField1;          // 0x18

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};
extern Message_1411CE910* g_0000000141E0FBC8;   // 0x0000000141E0FBC8

// Writes field 1 (a sub-message, or the default instance's) when present, then any unknown fields.
// 0x00000001411CE910
void sub_00000001411CE910(Message_1411CE910* pThis, CodedOutput_1411CE910* pOutput)
{
    if (pThis->HasBit(0))
        WriteMessage_1411CE910(1, pThis->pField1 ? pThis->pField1 : g_0000000141E0FBC8->pField1, pOutput);
    if (pThis->tUnknown.pNode && pThis->tUnknown.pNode->pData)
        pThis->tUnknown.Forward(pOutput);
}
