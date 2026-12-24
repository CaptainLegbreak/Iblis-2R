#include <algorithm>
#include <string.h>

void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
namespace Known_140BC60B0
{
extern const char g_00000001416A9258[];   // 0x00000001416A9258

// Writes bytes as lower-case hex text (an empty text when they do not fit) and returns the length that all of them need.
// 0x0000000140BC60B0
static __declspec(noinline) long long sub_0000000140BC60B0(char* szOut, unsigned long long nCapacity, const unsigned char* pSource, unsigned long long nSize)
{
    unsigned long long nNeeded = nSize * 2;
    if (szOut && nCapacity)
    {
        char* pOut = szOut;
        char* const pEnd = szOut + nCapacity - 1;
        long long i = 0;
        while (pOut < pEnd)
        {
            if (i >= nSize || pEnd - pOut < 2)
                break;
            *pOut++ = g_00000001416A9258[pSource[i] >> 4];
            *pOut++ = g_00000001416A9258[pSource[i] & 0xF];
            ++i;
        }
        if (pOut != szOut + nNeeded)
            *szOut = 0;
        else
            *pOut = 0;
    }
    return nNeeded;
}
}
using Known_140BC60B0::sub_0000000140BC60B0;
void sub_0000000140B18EA0(unsigned int* pDigest, const unsigned char* pData, unsigned long long nSize);   // 0x0000000140B18EA0

struct Key_140B36B00
{
    unsigned char aBytes[16];
};

// A key as hex text.
struct KeyText_140B36B00
{
    char szText[0x21];
    KeyText_140B36B00(const Key_140B36B00& tKey) { sub_0000000140BC60B0(szText, sizeof(szText), tKey.aBytes, sizeof(tKey.aBytes)); }
};

struct Digest_140B36B00
{
    unsigned long long aWords[2];
};

inline Digest_140B36B00 DigestOf_140B36B00(const void* pData, unsigned long long nSize)
{
    Digest_140B36B00 tDigest;
    sub_0000000140B18EA0((unsigned int*)&tDigest, (const unsigned char*)pData, nSize);
    return tDigest;
}

struct BlockEntry_140B36B00
{
    char pad_0000[0x10];
    Digest_140B36B00 tDigest;           // 0x10
    unsigned int nOffset;               // 0x20
};

struct PatchManifest_140B36B00
{
    void* pTact;                        // 0x00
    Key_140B36B00 tKey;                 // 0x08
    unsigned int nFileSize;             // 0x18
    unsigned char nTargetKeySize;       // 0x1C
    unsigned char nSourceKeySize;       // 0x1D
    unsigned char nPatchKeySize;        // 0x1E
    char pad_001F[5];
    unsigned int nBlockSize;            // 0x24
    char pad_0028[0x40];
    unsigned char* pBlock;              // 0x68
    unsigned char* pBuffer;             // 0x70
    bool bWholeFile;                    // 0x78

    // Where a block's records end: a record with no patches stops them.
    const unsigned char* EndOfRecords(const unsigned char* pData, unsigned int nSize) const
    {
        const int nPatchSize = nSourceKeySize + 10 + nPatchKeySize;
        const unsigned char* const pEnd = pData + nSize;
        for (const unsigned char* p = pData; p < pEnd;)
        {
            const unsigned int nPatches = *p;
            if (nPatches == 0)
                return p + 1;
            p += nTargetKeySize + 6 + nPatches * nPatchSize;
        }
        return pEnd;
    }
    unsigned int UsedSize(unsigned int nSize) const { return (unsigned int)(EndOfRecords(pBlock, nSize) - pBlock); }
};
unsigned char sub_0000000140B369E0(PatchManifest_140B36B00* pThis, void* pBuffer, unsigned int nOffset, unsigned int nSize);   // 0x0000000140B369E0

// Makes one block of a patch manifest the current one, reading it when the file isn't in memory, and checks its hash.
// 0x0000000140B36B00
unsigned char sub_0000000140B36B00(PatchManifest_140B36B00* pThis, const BlockEntry_140B36B00* pEntry)
{
    const unsigned int nSize = std::min(pThis->nFileSize - pEntry->nOffset, pThis->nBlockSize);
    if (pThis->bWholeFile)
        pThis->pBlock = pThis->pBuffer + pEntry->nOffset;
    else
    {
        pThis->pBlock = pThis->pBuffer;
        const unsigned char nResult = sub_0000000140B369E0(pThis, pThis->pBlock, pEntry->nOffset, nSize);
        if (nResult != 0)
        {
            KeyText_140B36B00 tText(pThis->tKey);
            return nResult;
        }
    }
    const unsigned int nUsed = pThis->UsedSize(nSize);
    const unsigned char* const pData = pThis->pBlock;
    if (nUsed > nSize)
    {
        const KeyText_140B36B00 tText(pThis->tKey);
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Invalid patch manifest block. Block data corrupted, using key: %s", tText.szText);
        return 8;
    }
    const Digest_140B36B00 tDigest = DigestOf_140B36B00(pData, nUsed);
    if (memcmp(&pEntry->tDigest, &tDigest, 16) != 0)
    {
        const KeyText_140B36B00 tText(pThis->tKey);
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Invalid patch manifest block. Block hash mismatch, using key: %s", tText.szText);
        return 8;
    }
    return 0;
}
