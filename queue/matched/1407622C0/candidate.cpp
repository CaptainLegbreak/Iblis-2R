#include <cstdint>

#include <string.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// String with a 16-byte inline buffer; the capacity's top bit marks storage it does not own.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_140C2E2D0
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
    long long nCapacity;        // 0x10
};

struct Node_1407622C0
{
    char _unk00[0x30];
    int nValue;                 // 0x30
};

uint64_t sub_000000014005F960(const void* key, uint64_t len);   // 0x000000014005F960
Node_1407622C0** sub_0000000140064A60(unsigned long long nIndex, Node_1407622C0** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60
// iblis: differs the bucket chain node type depends on the table; this table keeps an int at 0x30

extern const unsigned char g_0000000141578F50[256];   // 0x0000000141578F50

struct NameTable_1407622C0
{
    char _unk00[0x18];
    unsigned long long nBucketCount;    // 0x18
    Node_1407622C0** ppBuckets;         // 0x20
    char _unk28[0x14];
    int nDefault;                       // 0x3C
};

// Returns the value the table maps the name to (compared in lower case), -1 when it has none, or the
// table's default for an empty name.
// 0x00000001407622C0
int sub_00000001407622C0(void* pArg1, const char* szName)
{
    NameTable_1407622C0* pThis = (NameTable_1407622C0*)pArg1;
    if (!szName || !*szName)
        return pThis->nDefault;

    String_1400357E0 tName;
    sub_000000014005CDB0(&tName, szName, strlen(szName));
    char* pChar = tName.pData;
    char* pEnd = tName.pData + tName.nSize;
    while (*pChar && pChar < pEnd)
    {
        *pChar = g_0000000141578F50[(unsigned char)*pChar];
        ++pChar;
    }

    int nResult = -1;
    char* pData = tName.pData;
    Node_1407622C0** ppBuckets = pThis->ppBuckets;
    if (ppBuckets)
    {
        unsigned long long nHash = sub_000000014005F960((const void*)pData, tName.nSize);
        unsigned long long nIndex = (pThis->nBucketCount - 1) & nHash;
        Node_1407622C0* pNode = *sub_0000000140064A60(nIndex, &ppBuckets[nIndex], reinterpret_cast<const String_140C2E2D0*>(&tName));
        if (pNode)
            nResult = pNode->nValue;
    }
    if (!tName.bNotOwned)
        sub_0000000140B3AC60()->Free(pData);
    return nResult;
}
