void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
void sub_0000000140BC60B0(void* pOut, void* pCapacity, void* pSource, int nSize);   // 0x0000000140BC60B0
// iblis: differs the second argument is the text buffer's size here
extern const char* g_0000000141D1C710[];   // 0x0000000141D1C710
unsigned char sub_0000000140B31BB0(unsigned int nGroup);   // 0x0000000140B31BB0
#include <stdlib.h>

struct Key_140B3F720
{
    unsigned long long aWords[2];
};
struct Span_140B3F720
{
    unsigned long long nOffset;
    unsigned int nSize;
};

// How a key is cut into an archive's number and a place in it.
struct Layout_140B3F720
{
    unsigned int n00;                       // 0x00
    unsigned int nAlignment;                // 0x04
    char pad_0008[0x18];
    unsigned long long nFileShift;          // 0x20
    unsigned long long nPlaceShift;         // 0x28
    unsigned long long nFileMask;           // 0x30
    unsigned long long nPlaceMask;          // 0x38
    unsigned long long nOffsetMask;         // 0x40
    char pad_0048[8];
};
struct Store_140B3F720;
unsigned int sub_0000000140B5B740(Store_140B3F720* pStore, unsigned long long nFile, unsigned long long nPlace, const Span_140B3F720* pSpan, void* pBuffer, unsigned int* pRead, unsigned int nLayout);   // 0x0000000140B5B740

struct Store_140B3F720
{
    void* p0000;
    unsigned int nMode;                     // 0x08
    bool bOpen;                             // 0x0C
    char pad_000D[3];
    unsigned long long nLayoutShift;        // 0x10
    unsigned long long nLayoutMask;         // 0x18
    char pad_0020[0x88];
    unsigned int nLayouts;                  // 0xA8
    Layout_140B3F720* pLayouts;                     // 0xB0

    unsigned int Read(const Key_140B3F720& tKey, unsigned long long nOffset, unsigned int nSize, void* pBuffer, unsigned int* pRead)
    {
        if (!this || !bOpen)
            return 6;
        if (nMode != 0)
            return 5;
        const unsigned long long nBits = _byteswap_uint64(tKey.aWords[1]);
        const unsigned long long nLayout = nBits >> nLayoutShift & nLayoutMask;
        if (nLayout > 0xFFFFFFFF || nLayout >= nLayouts)
            return 10;
        const Layout_140B3F720& t = pLayouts[(unsigned int)nLayout];
        const Span_140B3F720 tSpan = { (nBits & t.nOffsetMask) * t.nAlignment + nOffset, nSize };
        return sub_0000000140B5B740(this, nBits >> t.nFileShift & t.nFileMask, nBits >> t.nPlaceShift & t.nPlaceMask, &tSpan, pBuffer, pRead, (unsigned int)nLayout);
    }
};

struct Container_140B3F720
{
    char pad_0000[0xA8];
    Store_140B3F720* pStore;                        // 0xA8
};

// Reads a span of a file in the static container.
// 0x0000000140B3F720
unsigned char sub_0000000140B3F720(Container_140B3F720* pThis, const Key_140B3F720* pKey, void* pBuffer, unsigned long long nOffset, unsigned int nSize)
{
    unsigned int nRead = 0;
    const Key_140B3F720 tKey = *pKey;
    const unsigned int nError = pThis->pStore->Read(tKey, nOffset, nSize, pBuffer, &nRead);
    if (nError != 0)
    {
        if (nError != 3)
        {
            char szKey[0x21];
            sub_0000000140BC60B0(szKey, reinterpret_cast<void*>(sizeof(szKey)), const_cast<Key_140B3F720*>(pKey), 16);
            sub_0000000140BD1C10("tact", 4, "<>", 0, "Failed to read file span from static container using key %s. Error (%u): %s", szKey, nError, g_0000000141D1C710[nError]);
        }
        return sub_0000000140B31BB0(nError);
    }
    if (nRead < nSize)
        return 3;
    if (nRead != nSize)
    {
        char szKey[0x21];
        sub_0000000140BC60B0(szKey, reinterpret_cast<void*>(sizeof(szKey)), const_cast<Key_140B3F720*>(pKey), 16);
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Failed to read file span from static container using key %s. Requested %u bytes at offset %llu but only got %u.", szKey, nSize, nOffset, nRead);
        return 1;
    }
    return 0;
}
