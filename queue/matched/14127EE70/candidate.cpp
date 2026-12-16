// Clears the message: its scalar block, nested inlined child messages, presence bits and unknown fields.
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

struct UnknownField_14127EE70
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_14127EE70
{
    UnknownField_14127EE70* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_14127EE70
{
    UnknownFields_14127EE70* pFields;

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

struct GrandChild_14127EE70;
void sub_0000000141280C90(GrandChild_14127EE70* pThis);   // 0x0000000141280C90

struct GrandChild_14127EE70
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_14127EE70 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14

    void Clear()
    {
        sub_0000000141280C90(this);
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Child_14127EE70
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_14127EE70 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    GrandChild_14127EE70* pGrandChild;      // 0x18
    unsigned char aFlags20[3];              // 0x20

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear()
    {
        if (aHasBits[0] & 0x0F)
        {
            memset(aFlags20, 0, sizeof(aFlags20));
            if (HasBit(0) && pGrandChild)
                pGrandChild->Clear();
        }
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_14127EE70
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_14127EE70 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Child_14127EE70* pChild;                // 0x18
    unsigned int aValues20[4];              // 0x20

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x000000014127EE70
void Message_14127EE70::Clear()
{
    if (aHasBits[0] & 0x7F)
    {
        memset(aValues20, 0, sizeof(aValues20));
        if (HasBit(0) && pChild)
            pChild->Clear();
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
