// Ported by tools/clone_port.py from the verified 0x000000014124FC70 (Message_14124FC70::Clear): the same code once relocations are masked.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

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

// protobuf's release GOOGLE_DCHECK: dead code whose temporaries keep rcx's home slot.
#define GOOGLE_DCHECK(EXPRESSION) \
    while (false) (EXPRESSION) ? (void)0 : LogFinisher() = LogMessage(3, __FILE__, __LINE__) << "CHECK failed: " #EXPRESSION ": "

struct UnknownField
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields
{
    UnknownField* pData;        // 0x00
    unsigned long long nSize;   // 0x08
};

struct UnknownFieldSet
{
    UnknownFields* pFields;

    void ClearFallback()
    {
        GOOGLE_DCHECK(pFields != 0);
        for (int i = 0; i < pFields->nSize; i++)
            pFields->pData[i].Delete();
        pFields->nSize = 0;
    }

    void sub_00000001411A1F30()
    {
        if (pFields != 0)
            ClearFallback();
    }
};

void Clear(void* pValue);   // 0x000000014073EF30
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

struct Message_14124FC70
{
    void* pVtbl;                // 0x00
    UnknownFieldSet tUnknown;   // 0x08
    int nHasBits;               // 0x10
    int nCachedSize;            // 0x14
    void* pValue;

    void sub_00000001411A1F30();
};

// 0x00000001411A1F30
void Message_14124FC70::sub_00000001411A1F30()
{
    if ((nHasBits & 1) && pValue)
        Clear(pValue);
    memset(&nHasBits, 0, sizeof(nHasBits));
    tUnknown.sub_00000001411A1F30();
}
