#include <cstring>
// Reserves room for a key's data in the storage, writes the header that lets the entry be rebuilt, and marks the header's
// span as resident.
struct Files_140AECB60;
struct Key_140AD3F10
{
    unsigned long long aWords[2];
};
struct Span_140AD3F10
{
    unsigned long long nOffset;
    unsigned int nSize;
};
int sub_0000000140AECB60(Files_140AECB60* pFiles, const Key_140AD3F10* pKey, unsigned long long nOffset, const Span_140AD3F10* pSpan, bool bFlag);   // 0x0000000140AECB60
int sub_0000000140AEC320(Files_140AECB60* pFiles, const Key_140AD3F10* pKey, unsigned char nSegment, unsigned int nSize, Span_140AD3F10* pSpan);   // 0x0000000140AEC320
bool sub_0000000140AEB1E0(unsigned char* pHeader, unsigned int nHeaderSize, const Key_140AD3F10* pKey, const Span_140AD3F10* pSpan, bool bFlag);   // 0x0000000140AEB1E0
struct Writer_140AEAA30;
unsigned int sub_0000000140AEAA30(Writer_140AEAA30* pWriter, const void* pData, unsigned long long nOffset, unsigned int nSize);   // 0x0000000140AEAA30
void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
long long sub_0000000140B4BD10(char* szOut, unsigned long long nCapacity, const unsigned char* pSource, unsigned long long nSize);   // 0x0000000140B4BD10
extern const char* g_0000000141C2D560[];   // 0x0000000141C2D560

struct Container_140AE3730
{
    char _unk0x00[0x58];
    char tFiles[0x9D0];                     // 0x58
    Writer_140AEAA30* pWriter;              // 0xA28
};

struct KeyText_140AE3730
{
    char sz[33];

    explicit KeyText_140AE3730(const Key_140AD3F10* pKey)
    {
        sub_0000000140B4BD10(sz, sizeof(sz), (const unsigned char*)pKey, 16);
    }
};

static inline unsigned int WriteSpan(Container_140AE3730* pThis, const Key_140AD3F10* pKey, const Span_140AD3F10* pSpan, unsigned long long nOffset, const void* pData)
{
    if (pSpan->nSize == 0)
        return 0;
    unsigned int nError = sub_0000000140AEAA30(pThis->pWriter, pData, nOffset, pSpan->nSize);
    if (nError != 0)
    {
        KeyText_140AE3730 tKey(pKey);
        sub_0000000140B57020("casc", 4, "<>", 0, "Failed to write file data for key '%s' to storage. Error (%u): %s", tKey.sz, nError, g_0000000141C2D560[nError]);
        return nError;
    }
    nError = sub_0000000140AECB60((Files_140AECB60*)pThis->tFiles, pKey, 0, pSpan, true);
    if (nError != 0)
    {
        KeyText_140AE3730 tKey(pKey);
        sub_0000000140B57020("casc", 4, "<>", 0, "Failed to update residency for key '%s'. Error (%u): %s", tKey.sz, nError, g_0000000141C2D560[nError]);
        return nError;
    }
    return 0;
}

// 0x0000000140AE3730
unsigned int sub_0000000140AE3730(Container_140AE3730* pThis, const Key_140AD3F10* pKey, unsigned int nSize, Span_140AD3F10* pSpan)
{
    if (nSize > 0x3FFFFE02)
        return 22;
    const unsigned int nAllocSize = nSize + 30;
    Files_140AECB60* pFiles = (Files_140AECB60*)pThis->tFiles;
    unsigned int nError = sub_0000000140AEC320(pFiles, pKey, 0, nAllocSize, pSpan);
    if (nError == 12 && pSpan->nSize == nAllocSize)
        return 0;
    if (nError != 0)
        return nError;
    unsigned char aHeader[30];
    if (!sub_0000000140AEB1E0(aHeader, sizeof(aHeader), pKey, pSpan, false))
    {
        sub_0000000140B57020("casc", 4, "<>", 0, "Failed to serialize reconstruction header.");
        return 1;
    }
    Span_140AD3F10 tHeader;
    tHeader.nOffset = 0;
    tHeader.nSize = sizeof(aHeader);
    nError = WriteSpan(pThis, pKey, &tHeader, pSpan->nOffset, aHeader);
    return nError;
}
