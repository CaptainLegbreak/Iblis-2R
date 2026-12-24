#include <cstdint>
#include "D2Assert.h"
#include <string.h>

struct Table_140761FF0;
struct Pair_140761FF0
{
    unsigned int nKey;
    int nValue;
};

struct Table_140761FF0
{
    Pair_140761FF0* pEntries;
    unsigned long long nCount;
};
// 0x0000000140761FF0
static __declspec(noinline) int sub_0000000140761FF0(const Table_140761FF0* pTable, unsigned int nKey)
{
    Pair_140761FF0* pFirst = pTable->pEntries;
    Pair_140761FF0* pLast = pTable->pEntries + pTable->nCount;
    while (pFirst != pLast)
    {
        Pair_140761FF0* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < nKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    if (pFirst != pTable->pEntries + pTable->nCount && pFirst->nKey == nKey)
        return pFirst->nValue;
    return -1;
}
struct NameTable_1407622C0;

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
// 0x00000001407622C0
static __declspec(noinline) int sub_00000001407622C0(NameTable_1407622C0* pThis, const char* szName)
{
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

struct D2DataTablesStrc
{
    char unk0000[0xB8];
    Table_140761FF0* pCodes;            // 0x0B8
    char unk00C0[0x1170 - 0xC0];
    NameTable_1407622C0* pNames;        // 0x11A8
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;      // 0x00
    void* pUnused;                      // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct Record_1402661B0
{
    char unk000[0x1C4];
    short aBase[8];                     // 0x1C4
    char aKind[8];                      // 0x1D4
    short aIndex[8];                    // 0x1DC
};

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

// 0x00000001402661B0
void sub_00000001402661B0(unsigned char nVersion, const char* szName, Record_1402661B0* pRecord, int nSlot)
{
    if (!pRecord || (unsigned int)nSlot > 7)
        return;
    D2DataTablesStrc* pTables = GetTables(nVersion);
    pRecord->aKind[nSlot] = 0;
    pRecord->aIndex[nSlot] = -1;
    if (pRecord->aBase[nSlot] < 0 || !szName)
        return;
    if (strlen(szName) <= 3)
    {
        char aBuffer[4];
        unsigned long long nFull = strlen(szName);
        unsigned long long nLength = nFull < 3 ? nFull : 3;
        memcpy(aBuffer, szName, nLength);
        *(aBuffer + nLength) = 0;
        const char* s = aBuffer;
        char code[4];
        if (!s[0])
        {
            code[0] = ' ';
            code[1] = ' ';
            code[2] = ' ';
            code[3] = ' ';
        }
        else
        {
            code[0] = s[0];
            if (!s[1])
            {
                code[1] = ' ';
                code[2] = ' ';
                code[3] = ' ';
            }
            else
            {
                code[1] = s[1];
                if (!s[2])
                {
                    code[2] = ' ';
                    code[3] = ' ';
                }
                else
                {
                    code[2] = s[2];
                    code[3] = s[3] == 0 ? ' ' : s[3];
                }
            }
        }
        unsigned int nKey;
        memcpy(&nKey, code, 4);
        char nKind = (char)sub_0000000140761FF0(pTables->pCodes, nKey);
        pRecord->aKind[nSlot] = nKind;
        if (nKind >= 0 && nKind != 14)
            return;
    }
    pRecord->aKind[nSlot] = 14;
    pRecord->aIndex[nSlot] = (short)sub_00000001407622C0(pTables->pNames, szName);
}
