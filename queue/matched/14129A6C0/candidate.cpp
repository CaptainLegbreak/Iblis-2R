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

struct UnknownField_14129A6C0
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_14129A6C0
{
    UnknownField_14129A6C0* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_14129A6C0
{
    UnknownFields_14129A6C0* pFields;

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

struct Message_141179810
{
    void Clear();   // 0x0000000141179810
};

struct Message_14129B4B0
{
    void Clear();   // 0x000000014129B4B0
};

struct Item_14129A6C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
};

struct ItemList_14129A6C0
{
    Item_14129A6C0** ppItems;   // 0x00
    int nCount;                 // 0x08
    int nAllocated;             // 0x0C

    void Clear()
    {
        for (int i = 0; i < nCount; i++)
            ppItems[i]->Clear();
        nCount = 0;
    }
};

struct Child_14129A6C0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_14129A6C0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_141179810* pFirst;              // 0x18
    Message_14129B4B0* pSecond;             // 0x20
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

struct Message_14129A6C0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_14129A6C0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Child_14129A6C0* pChild;                // 0x18
    ItemList_14129A6C0 tItems;              // 0x20

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x000000014129A6C0
void Message_14129A6C0::Clear()
{
    if (HasBit(0) && pChild)
        pChild->Clear();
    tItems.Clear();
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
