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

struct UnknownField_1411EFB50
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_1411EFB50
{
    UnknownField_1411EFB50* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_1411EFB50
{
    UnknownFields_1411EFB50* pFields;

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

struct Message_140752410
{
    void Clear();   // 0x0000000140752410
};

struct Message_14119CD90
{
    void Clear();   // 0x000000014119CD90
};

struct Item_1407245B0;
struct List_1407245B0
{
    Item_1407245B0** ppItems;
    int nCount;
};

void sub_00000001407245B0(List_1407245B0* pThis);   // 0x00000001407245B0

struct RepeatedField_1411EFB50
{
    void* pElements;   // 0x00
    int nSize;         // 0x08
    int nTotal;        // 0x0C

    void Clear()
    {
        nSize = 0;
    }
};

struct Child_1411EFB50
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1411EFB50 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_140752410* pChild;              // 0x18
    ProtoString_1413B9650* pFirst;          // 0x20
    ProtoString_1413B9650* pSecond;         // 0x28
    RepeatedField_1411EFB50 tRepeated;      // 0x30
    int nRepeatedCachedSize;                // 0x40
    int nPad44;                             // 0x44
    List_1407245B0 tList;                   // 0x48
    char pad58[0x8];                        // 0x58
    unsigned long long nValue;              // 0x60

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear()
    {
        if (aHasBits[0] & 0x27)
        {
            if (HasBit(0) && pChild)
                pChild->Clear();
            auto* pEmpty = g_0000000141DEAF58;
            if (HasBit(1) && pFirst != pEmpty)
                pFirst->Clear();
            if (HasBit(2) && pSecond != pEmpty)
                pSecond->Clear();
            nValue = 0;
        }
        tRepeated.Clear();
        sub_00000001407245B0(&tList);
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_1411EFB50
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1411EFB50 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_140752410* pFirst;              // 0x18
    Message_140752410* pSecond;             // 0x20
    Message_14119CD90* pThird;              // 0x28
    Child_1411EFB50* pFourth;               // 0x30

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001411EFB50
void Message_1411EFB50::Clear()
{
    if (aHasBits[0] & 0xF)
    {
        if (HasBit(0) && pFirst)
            pFirst->Clear();
        if (HasBit(1) && pSecond)
            pSecond->Clear();
        if (HasBit(2) && pThird)
            pThird->Clear();
        if (HasBit(3) && pFourth)
            pFourth->Clear();
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
