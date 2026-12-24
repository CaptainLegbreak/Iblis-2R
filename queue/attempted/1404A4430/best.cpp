#include "D2Assert.h"

// A byte buffer read record by record.
struct Buffer_1404A4430
{
    char pad00[8];
    unsigned char* pData;                   // 0x08
    unsigned long long nSize;               // 0x10
};

// One record: its payload (after the 2-byte length) and the end of the record (past a 4-byte tail).
struct Record_1404A4430
{
    unsigned char* pPayload;                // 0x00
    unsigned char* pEnd;                    // 0x08
    bool bValid;                            // 0x10
};

// Reads the record at the offset and moves the offset past it; at the end of the data it empties the buffer and
// returns no record.
// 0x00000001404A4430
Record_1404A4430* sub_00000001404A4430(Buffer_1404A4430* pBuffer, Record_1404A4430* pResult, unsigned long long* pOffset)
{
    unsigned long long nOffset = *pOffset;
    if (pBuffer->nSize == nOffset)
    {
        pBuffer->nSize = 0;
        *pOffset = 0;
        pResult->bValid = false;
        return pResult;
    }
    D2_ASSERT(pBuffer->nSize > nOffset && pBuffer->nSize - nOffset > 6);
    unsigned long long nLeft = pBuffer->nSize - nOffset;
    unsigned char* pRecord = pBuffer->pData + nOffset;
    unsigned long long nLength = *(unsigned short*)pRecord;
    D2_ASSERT(nLeft - 6 >= nLength);
    pRecord += 2;
    unsigned char* pEnd = pRecord + (nLength + 4);
    *pOffset = nOffset + 6 + nLength;
    pResult->bValid = true;
    pResult->pPayload = pRecord;
    pResult->pEnd = pEnd;
    return pResult;
}
