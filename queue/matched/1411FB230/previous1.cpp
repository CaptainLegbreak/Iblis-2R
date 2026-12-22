struct Unknown_14074CA20
{
    void* p0;                  // 0x00
    void* p8;                           // 0x08 (non-null when there are unknown fields)
};

// protobuf's release GOOGLE_DCHECK (stubs/common.h): its dead LogFinisher/LogMessage temporaries stay in the frame.
struct LogMessage
{
    LogMessage(int nLevel, const char* szFile, int nLine);
    ~LogMessage();
    LogMessage& operator<<(const char* szText);
    char aData[0x30];
};

struct LogFinisher
{
    void operator=(LogMessage& tMessage);
};

#define GOOGLE_DCHECK(EXPRESSION) \
    while (false) (EXPRESSION) ? (void)0 : LogFinisher() = LogMessage(3, __FILE__, __LINE__) << "CHECK failed: " #EXPRESSION ": "

// CodedOutputStream, the direct-buffer part.
struct CodedOutputStream_1411FB230
{
    void* pStream;                          // 0x00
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

struct IMessage_1411FB230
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
    virtual void SerializeWithCachedSizes(CodedOutputStream_1411FB230* pOutput);
    virtual unsigned char* SerializeWithCachedSizesToArray(unsigned char* pTarget);
    virtual int GetCachedSize();
};

struct Message_1411FB230
{
    void* pVtbl;                            // 0x00
    Unknown_14074CA20* pUnknown;            // 0x08
    unsigned int nHasBits;                  // 0x10
    char unk0x14[0x04];
    IMessage_1411FB230* pField1;            // 0x18

    static Message_1411FB230* default_instance_;   // 0x0000000141E0FDF0
};

void sub_0000000140A6BA30(CodedOutputStream_1411FB230* pTarget, int nValue);   // 0x0000000140A6BA30
// iblis: differs the output stream is typed here because its direct-buffer fields are used inline
void Forward(Unknown_14074CA20** ppUnknown, CodedOutputStream_1411FB230* pOutput);   // 0x0000000140A6CB10
// iblis: differs the output stream is typed here because its direct-buffer fields are used inline

// WireFormatLite::WriteMessageMaybeToArray.
static inline void WriteMessageMaybeToArray_1411FB230(int nTag, IMessage_1411FB230* pValue, CodedOutputStream_1411FB230* pOutput)
{
    sub_0000000140A6BA30(pOutput, nTag);
    GOOGLE_DCHECK(pValue != 0);
    const int nSize = pValue->GetCachedSize();
    sub_0000000140A6BA30(pOutput, nSize);
    unsigned char* pTarget = pOutput->GetDirectBufferForNBytesAndAdvance(nSize);
    if (pTarget)
        pValue->SerializeWithCachedSizesToArray(pTarget);
    else
        pValue->SerializeWithCachedSizes(pOutput);
}

// Serializes a message with one optional sub-message (field 1), then any unknown fields.
// 0x00000001411FB230
void sub_00000001411FB230(Message_1411FB230* pThis, CodedOutputStream_1411FB230* pOutput)
{
    if (*(unsigned char*)&pThis->nHasBits & 1)
        WriteMessageMaybeToArray_1411FB230(0x0A, pThis->pField1 ? pThis->pField1 : Message_1411FB230::default_instance_->pField1, pOutput);
    if (pThis->pUnknown && pThis->pUnknown->p8)
        Forward(&pThis->pUnknown, pOutput);
}
