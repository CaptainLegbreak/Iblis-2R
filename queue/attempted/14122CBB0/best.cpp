// Serializes a message with one message field (1): the child (or the default instance's) goes out with its tag
// and cached size, straight into the output's buffer when it fits, otherwise through the stream; then the unknown
// fields when there are any.

struct Output_14122CBB0
{
    void* p00;                              // 0x00
    unsigned char* pBuffer;                 // 0x08
    int nBufferSize;                        // 0x10
};

struct Child_14122CBB0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08();
    virtual void SerializeWithCachedSizes(Output_14122CBB0* pOutput) const;   // slot 9
    virtual unsigned char* SerializeToArray(unsigned char* pTarget) const;   // slot 10
    virtual int GetCachedSize() const;   // slot 11
};

struct sub_00000001407548C0_Node
{
    void* p00;
    void* pValue;                                   // 0x08
};

struct sub_00000001407548C0_Handle
{
    sub_00000001407548C0_Node* pNode;               // 0x00
};

void sub_0000000140A6BA30(Output_14122CBB0* pOutput, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6CB10(sub_00000001407548C0_Handle* pHandle, Output_14122CBB0* pOutput);   // 0x0000000140A6CB10

struct Message_14122CBB0
{
    void* pVtbl;                            // 0x00
    sub_00000001407548C0_Handle tUnknown;   // 0x08
    unsigned int nHasBits;                  // 0x10
    char _unk0x14[4];
    Child_14122CBB0* pChild;                // 0x18
};
extern Message_14122CBB0* g_0000000141E0FFE0;   // 0x0000000141E0FFE0

// Writes a child message: its length, then its bytes, directly into the buffer when there is room.
inline void WriteMessage_14122CBB0(int nField, const Child_14122CBB0* pChild, Output_14122CBB0* pOutput)
{
    sub_0000000140A6BA30(pOutput, nField << 3 | 2);
    int nSize = pChild->GetCachedSize();
    sub_0000000140A6BA30(pOutput, nSize);
    if (pOutput->nBufferSize < nSize)
    {
        pChild->SerializeWithCachedSizes(pOutput);
        return;
    }
    {
        unsigned char* pTarget = pOutput->pBuffer;
        pOutput->nBufferSize -= nSize;
        pOutput->pBuffer = pTarget + nSize;
        if (pTarget)
        {
            pChild->SerializeToArray(pTarget);
            return;
        }
    }
    pChild->SerializeWithCachedSizes(pOutput);
}

// 0x000000014122CBB0
void sub_000000014122CBB0(Message_14122CBB0* pThis, Output_14122CBB0* pOutput)
{
    if (pThis->nHasBits & 1)
    {
        const Child_14122CBB0* pChild = pThis->pChild ? pThis->pChild : g_0000000141E0FFE0->pChild;
        WriteMessage_14122CBB0(1, pChild, pOutput);
    }
    if (pThis->tUnknown.pNode && pThis->tUnknown.pNode->pValue)
        sub_0000000140A6CB10(&pThis->tUnknown, pOutput);
}
