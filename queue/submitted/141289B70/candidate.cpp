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

struct ProtoString_1413B9650
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08

    void Clear()
    {
        pData[0] = 0;
        nSize = 0;
    }
};

extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct UnknownField_141289B70
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_141289B70
{
    UnknownField_141289B70* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_141289B70
{
    UnknownFields_141289B70* pFields;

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

struct Element_141289B70
{
    virtual ~Element_141289B70();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
};

struct RepeatedPtrField_141289B70
{
    Element_141289B70** ppElements;   // 0x00
    int nSize;                        // 0x08
    int nTotal;                       // 0x0C

    void Clear()
    {
        for (int i = 0; i < nSize; i++)
            ppElements[i]->Clear();
        nSize = 0;
    }
};

struct Message_141289B70
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_141289B70 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned long long nValue18;            // 0x18
    RepeatedPtrField_141289B70 tItems;      // 0x20
    int nPad30;                             // 0x30
    int nPad34;                             // 0x34
    ProtoString_1413B9650* pStr38;          // 0x38
    ProtoString_1413B9650* pStr40;          // 0x40
    ProtoString_1413B9650* pStr48;          // 0x48
    bool bFlag50;                           // 0x50

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x0000000141289B70
void Message_141289B70::Clear()
{
    if (aHasBits[0] & 0x3D)
    {
        auto* pEmpty = g_0000000141DEAF58;
        nValue18 = 0;
        if (HasBit(2) && pStr38 != pEmpty)
            pStr38->Clear();
        if (HasBit(3) && pStr40 != pEmpty)
            pStr40->Clear();
        if (HasBit(4) && pStr48 != pEmpty)
            pStr48->Clear();
        bFlag50 = false;
    }
    tItems.Clear();
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
