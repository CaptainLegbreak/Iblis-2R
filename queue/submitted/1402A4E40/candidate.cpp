#include "D2Assert.h"
#include <string.h>
struct D2DataTablesStrc;
struct D2DataTablesSlotStrc {D2DataTablesStrc* pTables; void* pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
struct Record_1402A4E40 {char bytes[160];};
struct Bucket_1402A4E40 {int count; Record_1402A4E40* Begin(){return reinterpret_cast<Record_1402A4E40*>(this+1);}};
struct Hash_1402A4E40 {char prefix[8];Bucket_1402A4E40* buckets[256];};
struct TableView_1402A4E40 {char prefix[0x14d8];Hash_1402A4E40* hash;};
inline Hash_1402A4E40* GetHash_1402A4E40(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return reinterpret_cast<TableView_1402A4E40*>(g_aDataTables[nVersion].pTables)->hash;
}
inline int HashKey_1402A4E40(const char* szKey)
{
    unsigned int nSum = 0;
    const unsigned char* p = (const unsigned char*)szKey;
    while (*p)
    {
        const int c = *p++;
        nSum += c;
    }
    return nSum & 0xFF;
}
inline int Equal_1402A4E40(const char* szA, const char* szB)
{
    D2_ASSERT(strlen(szA) <= 8);
    D2_ASSERT(strlen(szB) <= 8);
    const int nA = *(const int*)szA;
    const int nB = *(const int*)szB;
    szB += 4;
    szA += 4;
    if (nA != nB)
        return 0;
    if (*(const int*)szA != *(const int*)szB)
        return 0;
    return 1;
}
// 0x00000001402A4E40
Record_1402A4E40* sub_00000001402A4E40(unsigned char version, char* text)
{
    for (char* p = &text[0]; *p; ++p)
    {
        if (*p >= 'a' && *p <= 'z')
            *p = *p - 0x20;
    }
    Hash_1402A4E40* pHash = GetHash_1402A4E40(version);
    const int nHash = HashKey_1402A4E40(&text[0]);
    Bucket_1402A4E40* const pBucket = pHash->buckets[nHash];
    int nCount = pBucket->count;
    Record_1402A4E40* pRecord = (Record_1402A4E40*)((char*)pBucket + 4);
    for (; nCount > 0; --nCount)
    {
        if (Equal_1402A4E40(&text[0], &pRecord->bytes[0]))
            return pRecord;
        ++pRecord;
    }

    return nullptr;
}
