extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

// protobuf's release GOOGLE_DCHECK (stubs/common.h): its dead LogFinisher/LogMessage temporaries keep rcx's home slot.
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

struct UnknownField_1411ABA10
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_1411ABA10
{
    UnknownField_1411ABA10* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_1411ABA10
{
    UnknownFields_1411ABA10* pFields;

    void ClearFallback()
    {
        GOOGLE_DCHECK(pFields != 0);
        for (int i = 0; i < pFields->nSize; i++)
            pFields->pData[i].Delete();
        pFields->nSize = 0;
    }

    void Clear()
    {
        if (pFields != 0)
            ClearFallback();
    }
};

struct Message_14119CD90;
void sub_000000014119CD90(Message_14119CD90* pMessage);   // 0x000000014119CD90
struct Message_1411A9720;
void sub_00000001411A9720(Message_1411A9720* pMessage);   // 0x00000001411A9720

struct Message_1411ABA10
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1411ABA10 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_14119CD90* pChild0;
    Message_1411A9720* pChild1;
    Message_1411A9720* pChild2;
    unsigned long long nValue;

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001411ABA10
void Message_1411ABA10::Clear()
{
    if (aHasBits[0] & 0xF)
    {
        if (HasBit(0) && pChild0)
            sub_000000014119CD90(pChild0);
        if (HasBit(1) && pChild1)
            sub_00000001411A9720(pChild1);
        if (HasBit(2) && pChild2)
            sub_00000001411A9720(pChild2);
        nValue = 0;
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
