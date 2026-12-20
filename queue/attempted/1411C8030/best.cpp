struct String_14074CA20;
void sub_0000000140A6BA30(void* pOutput, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730

struct Node_1411C8030
{
    void* p0;
    void* p8;
};

struct Metadata_1411C8030
{
    Node_1411C8030* pNode;
    void Forward(void* pOutput);   // 0x0000000140A6CB10
};

struct Output_1411C8030
{
    void* pStream;                      // 0x00
    unsigned char* pBuffer;             // 0x08
    int nBufferSize;                    // 0x10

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

struct SubMessage_1411C8030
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
    virtual void SerializeWithCachedSizes(Output_1411C8030* pOutput) const;
    virtual unsigned char* InternalSerializeWithCachedSizesToArray(unsigned char* pTarget) const;
    virtual int GetCachedSize() const;
};

struct Message_1411C8030
{
    void* pVtbl;
    Metadata_1411C8030 tMetadata;       // 0x08
    unsigned int nHasBits;              // 0x10
    int n14;
    String_14074CA20* pName;            // 0x18
    SubMessage_1411C8030* pSub;         // 0x20
};

extern Message_1411C8030* g_0000000141E0FB88;   // 0x0000000141E0FB88
// iblis: differs the default instance is read here only for its sub-message field

inline void WriteMessageMaybeToArray_1411C8030(int nField, const SubMessage_1411C8030& tValue, Output_1411C8030* pOutput)
{
    sub_0000000140A6BA30(pOutput, (nField << 3) | 2);
    const int nSize = tValue.GetCachedSize();
    sub_0000000140A6BA30(pOutput, nSize);
    unsigned char* pTarget = pOutput->GetDirectBufferForNBytesAndAdvance(nSize);
    if (pTarget != nullptr)
        tValue.InternalSerializeWithCachedSizesToArray(pTarget);
    else
        tValue.SerializeWithCachedSizes(pOutput);
}

// Writes the string (field 1) and the sub-message (field 2) when set, then any unknown fields.
// 0x00000001411C8030
void sub_00000001411C8030(Message_1411C8030* pThis, Output_1411C8030* pOutput)
{
    bool bHasName = pThis->nHasBits & 1;
    if (bHasName)
        sub_0000000140A7C730(1, pThis->pName, pOutput);
    if (static_cast<unsigned char>(pThis->nHasBits >> 1) & 1)
        WriteMessageMaybeToArray_1411C8030(2, pThis->pSub ? *pThis->pSub : *g_0000000141E0FB88->pSub, pOutput);
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        pThis->tMetadata.Forward(pOutput);
}
