// Ported by tools/clone_port.py from the verified 0x0000000140742E00 (Message_140742E00::Clear): the same code once relocations are masked.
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

    void sub_000000014129E280()
    {
        if (pFields != 0)
            ClearFallback();
    }
};

struct Message_140754770;
struct Message_140754770;
struct Message_140754770
{
    void Message_140754770::Clear();   // 0x0000000140754770
};

struct Message_140752410;
struct Message_140752410;
struct Message_140752410
{
    void Message_140752410::Clear();   // 0x0000000140752410
};

struct Message_140A98A80;
struct Message_140A98A80;
struct Message_140A98A80
{
    void Message_140A98A80::Clear();   // 0x0000000140A98A80
};

struct Message_140742E00
{
    void* pVtbl;
    UnknownFieldSet tUnknown;
    unsigned int nHasBits;
    int nCachedSize;
    Message_140754770* pChild0;
    Message_140752410* pChild1;
    Message_140A98A80* pChild2;

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }

    void sub_000000014129E280();
};

// 0x000000014129E280
void Message_140742E00::sub_000000014129E280()
{
    if (nHasBits & 7)
    {
        if (HasBit(0) && pChild0)
            ((Message_140754770*)(pChild0))->Clear();
        if (HasBit(1) && pChild1)
            ((Message_140752410*)(pChild1))->Clear();
        if (HasBit(2) && pChild2)
            ((Message_140A98A80*)(pChild2))->Clear();
    }
    memset(&nHasBits, 0, sizeof(nHasBits));
    tUnknown.sub_000000014129E280();
}
