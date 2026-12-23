#include <cstdint>
#include "D2Assert.h"
#include <string.h>

struct Table_1407D2F30;
struct Pair_1407D2F30
{
    unsigned int nKey;
    int nValue;
};

struct Table_1407D2F30
{
    Pair_1407D2F30* pEntries;
    unsigned long long nCount;
};
// 0x00000001407D2F30
static __declspec(noinline) int sub_00000001407D2F30(const Table_1407D2F30* pTable, unsigned int nKey)
{
    Pair_1407D2F30* pFirst = pTable->pEntries;
    Pair_1407D2F30* pLast = pTable->pEntries + pTable->nCount;
    while (pFirst != pLast)
    {
        Pair_1407D2F30* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < nKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    if (pFirst != pTable->pEntries + pTable->nCount && pFirst->nKey == nKey)
        return pFirst->nValue;
    return -1;
}
struct NameTable_1407D3200;

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// String with a 16-byte inline buffer; the capacity's top bit marks storage it does not own.
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_140CA9E50
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
    long long nCapacity;        // 0x10
};

struct Node_1407D3200
{
    char _unk00[0x30];
    int nValue;                 // 0x30
};

uint64_t sub_0000000140064860(const void* key, uint64_t len);   // 0x0000000140064860
Node_1407D3200** sub_0000000140069FB0(unsigned long long nIndex, Node_1407D3200** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0
// iblis: differs the bucket chain node type depends on the table; this table keeps an int at 0x30

extern const unsigned char g_000000014165ACF0[256];   // 0x000000014165ACF0

struct NameTable_1407D3200
{
    char _unk00[0x18];
    unsigned long long nBucketCount;    // 0x18
    Node_1407D3200** ppBuckets;         // 0x20
    char _unk28[0x14];
    int nDefault;                       // 0x3C
};
// 0x00000001407D3200
static __declspec(noinline) int sub_00000001407D3200(NameTable_1407D3200* pThis, const char* szName)
{
    if (!szName || !*szName)
        return pThis->nDefault;

    String_140035890 tName;
    sub_000000014005CDA0(&tName, szName, strlen(szName));
    char* pChar = tName.pData;
    char* pEnd = tName.pData + tName.nSize;
    while (*pChar && pChar < pEnd)
    {
        *pChar = g_000000014165ACF0[(unsigned char)*pChar];
        ++pChar;
    }

    int nResult = -1;
    char* pData = tName.pData;
    Node_1407D3200** ppBuckets = pThis->ppBuckets;
    if (ppBuckets)
    {
        unsigned long long nHash = sub_0000000140064860((const void*)pData, tName.nSize);
        unsigned long long nIndex = (pThis->nBucketCount - 1) & nHash;
        Node_1407D3200* pNode = *sub_0000000140069FB0(nIndex, &ppBuckets[nIndex], reinterpret_cast<const String_140CA9E50*>(&tName));
        if (pNode)
            nResult = pNode->nValue;
    }
    if (!tName.bNotOwned)
        sub_0000000140BB4BD0()->Free(pData);
    return nResult;
}

struct D2DataTablesStrc
{
    char unk0000[0xB8];
    Table_1407D2F30* pCodes;            // 0x0B8
    char unk00C0[0x11A8 - 0xC0];
    NameTable_1407D3200* pNames;        // 0x11A8
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;      // 0x00
    void* pUnused;                      // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct Record_1402ADF20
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

// 0x00000001402ADF20
void sub_00000001402ADF20(unsigned char nVersion, const char* szName, Record_1402ADF20* pRecord, int nSlot)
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
        char nKind = (char)sub_00000001407D2F30(pTables->pCodes, nKey);
        pRecord->aKind[nSlot] = nKind;
        if (nKind >= 0 && nKind != 14)
            return;
    }
    pRecord->aKind[nSlot] = 14;
    pRecord->aIndex[nSlot] = (short)sub_00000001407D3200(pTables->pNames, szName);
}
