// Clears the message: its child when set (inlined), its repeated messages, its presence bits and its unknown fields.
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

struct ProtoString_14132B2C0
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08

    void Clear()
    {
        pData[0] = 0;
        nSize = 0;
    }
};

extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct UnknownField_141215B70
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A03A60
};

struct UnknownFields_141215B70
{
    UnknownField_141215B70* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_141215B70
{
    UnknownFields_141215B70* pFields;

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

struct Message_1410F52F0
{
    void Clear();   // 0x00000001410F52F0
};

struct Message_141216960
{
    void Clear();   // 0x0000000141216960
};

struct Item_141215B70
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
};

struct ItemList_141215B70
{
    Item_141215B70** ppItems;   // 0x00
    int nCount;                 // 0x08
    int nAllocated;             // 0x0C

    void Clear()
    {
        for (int i = 0; i < nCount; i++)
            ppItems[i]->Clear();
        nCount = 0;
    }
};

struct Child_141215B70
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_141215B70 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_1410F52F0* pFirst;              // 0x18
    Message_141216960* pSecond;             // 0x20
    int nValue;                             // 0x28

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear()
    {
        if (aHasBits[0] & 7)
        {
            if (HasBit(0) && pFirst)
                pFirst->Clear();
            nValue = 0;
            if (HasBit(2) && pSecond)
                pSecond->Clear();
        }
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_141215B70
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_141215B70 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Child_141215B70* pChild;                // 0x18
    ItemList_141215B70 tItems;              // 0x20

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x0000000141215B70
void Message_141215B70::Clear()
{
    if (HasBit(0) && pChild)
        pChild->Clear();
    tItems.Clear();
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
