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
struct CodedOutputStream_1412923F0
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

struct IMessage_1412923F0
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
    virtual void SerializeWithCachedSizes(CodedOutputStream_1412923F0* pOutput);
    virtual unsigned char* SerializeWithCachedSizesToArray(unsigned char* pTarget);
    virtual int GetCachedSize();
};

struct String_14074CA20;
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730
void sub_0000000140A7C490(int nKind, int nId, void* pEvent);   // 0x0000000140A7C490

struct Message_1412923F0
{
    void* pVtbl;                            // 0x00
    Unknown_14074CA20* pUnknown;            // 0x08
    unsigned int nHasBits;                  // 0x10
    char unk0x14[0x04];
    IMessage_1412923F0* pField;              // 0x18
    long long* pValues;                     // 0x20
    int nCount;                             // 0x28
};

struct Message;
extern Message* default_instance_;   // 0x0000000141E103A8

void sub_0000000140A6BA30(void* pOutput, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6BC10(void* pTarget, unsigned long long nValue);   // 0x0000000140A6BC10
void Forward(Unknown_14074CA20** ppUnknown, void* pOutput);   // 0x0000000140A6CB10

// WireFormatLite::WriteMessageMaybeToArray.
static inline void WriteMessageMaybeToArray_1412923F0(int nTag, IMessage_1412923F0* pValue, CodedOutputStream_1412923F0* pOutput)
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

// Serializes a message with a sub-message and a repeated zigzag 64-bit field, then any unknown fields.
// 0x00000001412923F0
void sub_00000001412923F0(Message_1412923F0* pThis, CodedOutputStream_1412923F0* pOutput)
{
    if (*(unsigned char*)&pThis->nHasBits & 1)
        WriteMessageMaybeToArray_1412923F0(0xA, pThis->pField ? pThis->pField : reinterpret_cast<Message_1412923F0*>(default_instance_)->pField, pOutput);

    for (int i = 0; i < pThis->nCount; ++i)
    {
        const long long nValue = pThis->pValues[i];
        sub_0000000140A6BA30(pOutput, 16);
        sub_0000000140A6BC10(pOutput, (unsigned long long)((nValue << 1) ^ (nValue >> 63)));
    }
    if (pThis->pUnknown && pThis->pUnknown->p8)
        Forward(&pThis->pUnknown, pOutput);
}
