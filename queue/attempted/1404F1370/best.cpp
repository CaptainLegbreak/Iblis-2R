#include "D2Assert.h"

struct Record_00000001404F1370
{
    const char* pBegin;                     // 0x00
    const char* pEnd;                       // 0x08
    bool bValid;                            // 0x10
};

struct Reader_00000001404F1370
{
    char aUnk00000[0x10020];
    const char* pData;                      // 0x10020
    unsigned long long nSize;               // 0x10028

    Record_00000001404F1370 Next(unsigned long long* pOffset);
};

// Reads the next length-prefixed record (2-byte length, payload, 4-byte trailer) at *pOffset and advances it; at the end
// of the data it resets the buffer and the offset and returns an invalid record.
// 0x00000001404F1370
Record_00000001404F1370 Reader_00000001404F1370::Next(unsigned long long* pOffset)
{
    Record_00000001404F1370 tRecord;
    unsigned long long nOffset = *pOffset;
    if (nSize == nOffset)
    {
        nSize = 0;
        *pOffset = 0;
        tRecord.bValid = false;
        return tRecord;
    }
    D2_ASSERT(nSize > nOffset && nSize - nOffset > 6);
    const char* pRecord = pData + nOffset;
    unsigned short nLength = *(const unsigned short*)pRecord;
    D2_ASSERT(nSize - nOffset - 6 >= nLength);
    const char* pPayload = pRecord + 2;
    const char* pTrailerEnd = pPayload + (nLength + 4);
    *pOffset = nOffset + 6 + nLength;
    tRecord.bValid = true;
    tRecord.pBegin = pPayload;
    tRecord.pEnd = pTrailerEnd;
    return tRecord;
}
