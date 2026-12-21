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
struct CodedOutputStream_14120ED60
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

struct IMessage_14120ED60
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
    virtual void SerializeWithCachedSizes(CodedOutputStream_14120ED60* pOutput);
    virtual unsigned char* SerializeWithCachedSizesToArray(unsigned char* pTarget);
    virtual int GetCachedSize();
};

struct Message_14120ED60
{
    void* pVtbl;                            // 0x00
    Unknown_14074CA20* pUnknown;            // 0x08
    unsigned int nHasBits;                  // 0x10
    char unk0x14[0x04];
    IMessage_14120ED60* pField;
    bool bValue;
};

struct Message;
extern Message* g_0000000141E0FE60;   // 0x0000000141E0FE60

void sub_0000000140A6BA30(void* pOutput, int nValue);   // 0x0000000140A6BA30
void Forward(Unknown_14074CA20** ppUnknown, void* pOutput);   // 0x0000000140A6CB10

// WireFormatLite::WriteMessageMaybeToArray.
static inline void WriteMessageMaybeToArray_14120ED60(int nTag, IMessage_14120ED60* pValue, CodedOutputStream_14120ED60* pOutput)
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

// Serializes a message with an optional sub-message and a Boolean, then any unknown fields.
// 0x000000014120ED60
void sub_000000014120ED60(Message_14120ED60* pThis, CodedOutputStream_14120ED60* pOutput)
{
    if (*(unsigned char*)&pThis->nHasBits & 1)
        WriteMessageMaybeToArray_14120ED60(0x0A, pThis->pField ? pThis->pField : reinterpret_cast<Message_14120ED60*>(g_0000000141E0FE60)->pField, pOutput);
    if (static_cast<unsigned char>(pThis->nHasBits >> 1) & 1)
    {
        const bool bValue = pThis->bValue;
        sub_0000000140A6BA30(pOutput, 96);
        sub_0000000140A6BA30(pOutput, bValue ? 1 : 0);
    }
    if (pThis->pUnknown && pThis->pUnknown->p8)
        Forward(&pThis->pUnknown, pOutput);
}
