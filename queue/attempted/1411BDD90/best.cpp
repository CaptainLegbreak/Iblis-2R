void sub_0000000140A6BA30(void* pOutput, int nValue);   // 0x0000000140A6BA30

struct Unknown_14074CA20
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08 (non-null when there are unknown fields)
};

void Forward(Unknown_14074CA20** ppUnknown, void* pOutput);   // 0x0000000140A6CB10

// The coded output stream's buffer window.
struct CodedOutput_1411BDD90
{
    void* p0;                               // 0x00
    unsigned char* pBuffer;                 // 0x08
    int nBufferSize;                        // 0x10
};

inline unsigned char* GetDirectBufferForNBytesAndAdvance_1411BDD90(CodedOutput_1411BDD90* pOutput, int nSize)
{
    if (pOutput->nBufferSize < nSize)
        return nullptr;
    unsigned char* pResult = pOutput->pBuffer;
    pOutput->nBufferSize -= nSize;
    pOutput->pBuffer += nSize;
    return pResult;
}

struct SubMessage_1411BDD90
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
    virtual void SerializeWithCachedSizes(CodedOutput_1411BDD90* pOutput) const;
    virtual unsigned char* SerializeWithCachedSizesToArray(unsigned char* pTarget) const;
    virtual int GetCachedSize() const;
};

inline void WriteMessageMaybeToArray_1411BDD90(int nField, const SubMessage_1411BDD90& tValue, CodedOutput_1411BDD90* pOutput)
{
    sub_0000000140A6BA30(pOutput, (nField << 3) | 2);
    int nSize = tValue.GetCachedSize();
    sub_0000000140A6BA30(pOutput, nSize);
    unsigned char* pTarget = GetDirectBufferForNBytesAndAdvance_1411BDD90(pOutput, nSize);
    if (pTarget)
        tValue.SerializeWithCachedSizesToArray(pTarget);
    else
        tValue.SerializeWithCachedSizes(pOutput);
}

struct Message_1411BDD90
{
    void* pVtbl;                            // 0x00
    Unknown_14074CA20* pUnknown;            // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    SubMessage_1411BDD90* pField1;          // 0x18
};
extern Message_1411BDD90* g_0000000141E0FB40;   // 0x0000000141E0FB40
// iblis: differs read here as this message type to reach its default field 1

// SerializeWithCachedSizes: field 1 (message, the default instance's when unset) when present, then the unknown
// fields.
// 0x00000001411BDD90
void sub_00000001411BDD90(Message_1411BDD90* pThis, CodedOutput_1411BDD90* pOutput)
{
    if (*(unsigned char*)&pThis->nHasBits & 1)
        WriteMessageMaybeToArray_1411BDD90(1, pThis->pField1 != nullptr ? *pThis->pField1 : *g_0000000141E0FB40->pField1, pOutput);
    if (pThis->pUnknown && pThis->pUnknown->p8)
        Forward(&pThis->pUnknown, pOutput);
}
