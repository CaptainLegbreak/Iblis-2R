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
struct CodedOutputStream_141198DA0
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

struct IMessage_141198DA0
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
    virtual void SerializeWithCachedSizes(CodedOutputStream_141198DA0* pOutput);
    virtual unsigned char* SerializeWithCachedSizesToArray(unsigned char* pTarget);
    virtual int GetCachedSize();
};

struct String_14074CA20;
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730

struct Message_141198DA0
{
    void* pVtbl;                            // 0x00
    Unknown_14074CA20* pUnknown;            // 0x08
    unsigned int nHasBits;                  // 0x10
    char unk0x14[0x04];
    const String_14074CA20* pString;
    IMessage_141198DA0* pField;
};

struct Deletable_0000000141197260;
extern Deletable_0000000141197260* g_0000000141E0F988;   // 0x0000000141E0F988

void sub_0000000140A6BA30(void* pOutput, int nValue);   // 0x0000000140A6BA30
void Forward(Unknown_14074CA20** ppUnknown, void* pOutput);   // 0x0000000140A6CB10

// WireFormatLite::WriteMessageMaybeToArray.
static inline void WriteMessageMaybeToArray_141198DA0(int nTag, IMessage_141198DA0* pValue, CodedOutputStream_141198DA0* pOutput)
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

// Serializes a message with an optional string and an optional sub-message, then any unknown fields.
// 0x0000000141198DA0
void sub_0000000141198DA0(Message_141198DA0* pThis, CodedOutputStream_141198DA0* pOutput)
{
    if (*(unsigned char*)&pThis->nHasBits & 1)
        sub_0000000140A7C730(1, pThis->pString, pOutput);
    if (static_cast<unsigned char>(pThis->nHasBits >> 1) & 1)
        WriteMessageMaybeToArray_141198DA0(0x12, pThis->pField ? pThis->pField : reinterpret_cast<Message_141198DA0*>(g_0000000141E0F988)->pField, pOutput);
    if (pThis->pUnknown && pThis->pUnknown->p8)
        Forward(&pThis->pUnknown, pOutput);
}
