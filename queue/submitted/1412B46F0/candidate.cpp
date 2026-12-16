// Clears the message: its numbers and name when set, its four repeated fields, its presence bits and its unknown fields.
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

struct UnknownField_1412B46F0
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_1412B46F0
{
    UnknownField_1412B46F0* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_1412B46F0
{
    UnknownFields_1412B46F0* pFields;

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

struct RepeatedField_1412B46F0
{
    void* pElements;   // 0x00
    int nSize;         // 0x08
    int nTotal;        // 0x0C

    void Clear()
    {
        nSize = 0;
    }
};

struct Message_1412B46F0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1412B46F0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_1413B9650* pName;           // 0x18
    RepeatedField_1412B46F0 tFirst;         // 0x20
    int nFirstCachedSize;                   // 0x30
    int nValue34;                           // 0x34
    int nValue38;                           // 0x38
    RepeatedField_1412B46F0 tSecond;        // 0x40
    int nSecondCachedSize;                  // 0x50
    RepeatedField_1412B46F0 tThird;         // 0x58
    int nThirdCachedSize;                   // 0x68
    RepeatedField_1412B46F0 tFourth;        // 0x70

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001412B46F0
void Message_1412B46F0::Clear()
{
    if (aHasBits[0] & 0x1D)
    {
        memset(&nValue34, 0, (char*)&nValue38 - (char*)&nValue34 + sizeof(nValue38));
        if (HasBit(0))
        {
            if (pName != g_0000000141DEAF58)
                pName->Clear();
        }
    }
    tFirst.Clear();
    tSecond.Clear();
    tThird.Clear();
    tFourth.Clear();
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
