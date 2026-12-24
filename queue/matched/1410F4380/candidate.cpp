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

struct UnknownField_1410F4380
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A03A60
};

struct UnknownFields_1410F4380
{
    UnknownField_1410F4380* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_1410F4380
{
    UnknownFields_1410F4380* pFields;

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

struct Item_1406B48B0
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Reset();
};

struct List_1406B48B0
{
    Item_1406B48B0** ppItems;   // 0x00
    int nCount;                 // 0x08
    int nCapacity;
    int nAllocated;
};

void sub_00000001406B48B0(List_1406B48B0* pList);   // 0x00000001406B48B0

struct Message_1410F4380
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1410F4380 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned long long nValue;
    List_1406B48B0 tList1;
    List_1406B48B0 tList2;
    unsigned long long nOther;
    List_1406B48B0 tList3;

    void Clear();
};

// 0x00000001410F4380
void Message_1410F4380::Clear()
{
    memset(&nValue, 0, sizeof(nValue));
    memset(&nOther, 0, sizeof(nOther));
    sub_00000001406B48B0(&tList1);
    sub_00000001406B48B0(&tList2);
    for (int i = 0; i < tList3.nCount; i++)
        tList3.ppItems[i]->Reset();
    tList3.nCount = 0;
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
