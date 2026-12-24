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

void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
extern const char* g_0000000141D1C710[];   // 0x0000000141D1C710
unsigned char sub_0000000140B31BB0(unsigned int nGroup);   // 0x0000000140B31BB0
struct Key_140B4D5D0
{
    unsigned long long aWords[2];
};
struct Span_140B4D5D0
{
    unsigned long long nOffset;
    unsigned int nSize;
    void Move(unsigned long long n) { nOffset += n; }
};
inline Key_140B4D5D0 CopyOf(const Key_140B4D5D0& t) { return t; }
struct Files_140B66AD0;
int sub_0000000140B66AD0(Files_140B66AD0* pFiles, const Key_140B4D5D0* pKey, unsigned long long nOffset, const Span_140B4D5D0* pSpan, bool bFlag);   // 0x0000000140B66AD0

static inline Span_140B4D5D0 Stored(const Span_140B4D5D0& t) { Span_140B4D5D0 r = t; r.nOffset += 0x1E; return r; }
struct Store_140B4D5D0
{
    char aUnk00[0x28];
    int nMode;                              // 0x28
    char aUnk2C[0x58 - 0x2C];
    char tFiles[0x10];                      // 0x58
    bool bOpen;                             // 0x68

    int RemoveSpan(const Key_140B4D5D0& tKey, const Span_140B4D5D0& tSpan)
    {
        if (!this || !bOpen)
            return 6;
        if (nMode == 2)
            return 5;
        unsigned int nWhat;
        Span_140B4D5D0 tStored = tSpan;
        tStored.nOffset = tStored.nOffset + 30ull; 
        int nError = sub_0000000140B66AD0((Files_140B66AD0*)tFiles, &tKey, *(unsigned long long*)&tStored, &tStored, false);
        if (nError >= 2 && nError <= 3)
            return 0;
        return nError;
    }
};
unsigned int sub_0000000140B5E4B0(Store_140B4D5D0* pStore, const Key_140B4D5D0& tKey, const Span_140B4D5D0& tSpan, void* pBuffer, unsigned int* pRead);   // 0x0000000140B5E4B0

static __forceinline void Hex1(char* szOut, const void* pKey, unsigned long long nKey, unsigned long long nSize) { sub_0000000140BC60B0(szOut, nSize, (const unsigned char*)pKey, nKey); }
template<int N> __forceinline void Hex2(char (&szOut)[N], int nKey, const void* pKey) { sub_0000000140BC60B0(szOut, N, (const unsigned char*)pKey, nKey); }
template<class K> __forceinline void Hex3(char (&szOut)[0x21], const K& tKey) { const unsigned long long nKey = sizeof(K); sub_0000000140BC60B0(szOut, nKey * 2 + 1, (const unsigned char*)&tKey, nKey); }
template<class K> __forceinline void Hex4(char (&szOut)[0x21], const K& tKey) { unsigned int nKey = sizeof(K); unsigned int nOut = nKey * 2 + 1; sub_0000000140BC60B0(szOut, nOut, (const unsigned char*)&tKey, nKey); }
struct Bytes_4D5D0 { const unsigned char* p; unsigned long long n; };
static __forceinline void Hex5(Bytes_4D5D0 t, char* szOut, unsigned long long nOut) { sub_0000000140BC60B0(szOut, nOut, t.p, t.n); }
struct KeyText1 { char sz[0x21]; __forceinline KeyText1(const Key_140B4D5D0& tKey) { Hex3(sz, tKey); } };
struct KeyText2 { char sz[0x21]; __forceinline KeyText2(const Key_140B4D5D0& tKey) { Hex3(sz, tKey); } __forceinline ~KeyText2() {} };
struct KeyText3 { char sz[0x21]; };
static __forceinline KeyText3 Text3(const Key_140B4D5D0& tKey) { KeyText3 t; Hex3(t.sz, tKey); return t; }
struct KeyText4 { char sz[0x21]; __forceinline void Set(const Key_140B4D5D0& tKey) { Hex3(sz, tKey); } };
struct KeyText5 { char* p; char sz[0x21]; __forceinline KeyText5(const Key_140B4D5D0& tKey) : p(sz) { sub_0000000140BC60B0(p, 0x21, (const unsigned char*)&tKey, 16); } };
static inline void Nothing(const char*) {}
static inline void Nothing2(const char* sz, unsigned int n) { if (n == 0xFFFFFFFF && !sz) sub_0000000140BD1C10("tact", 1, "<>", 0, "%s", sz); }
static __declspec(noinline) void Nothing3(const char*) {}
static const int kLevel = 4;
static __declspec(noinline) bool Text4(const char*) { return true; }
static inline void Nothing4(const char* sz) { if (sz) return; sub_0000000140BD1C10("tact", 1, "<>", 0, "%s", sz); }
struct Container_140B4D5D0
{
    char aUnk00[0xD0];
    Store_140B4D5D0* pStore;                        // 0xD0

    // 0x0000000140B4DE70, inlined here
    unsigned char RemoveSpan(const Key_140B4D5D0* pKey, unsigned long long nOffset, unsigned int nSize)
    {
        Span_140B4D5D0 tSpan = { nOffset, nSize };
        Key_140B4D5D0 tKey = *pKey;
        unsigned int nError = pStore->RemoveSpan(tKey, tSpan);
        if (nError)
        {
            char szKey[33];
            Hex5(Bytes_4D5D0{ (const unsigned char*)pKey, 16 }, szKey, sizeof(szKey));
            sub_0000000140BD1C10("tact", 4, "<>", 0, "Failed to remove file span from dynamic container using key %s. Error (%u) : %s", szKey, nError, g_0000000141D1C710[nError]);
        }
        return 0;
    }
};

// Reads a span of a file in the dynamic container; what is missing at its end is removed from the container.
// 0x0000000140B4D5D0
unsigned char sub_0000000140B4D5D0(Container_140B4D5D0* pThis, const Key_140B4D5D0* pKey, void* pBuffer, unsigned long long nOffset, unsigned int nSize)
{
    unsigned int nRead = 0;
    const Key_140B4D5D0 tKey = *pKey;
    const unsigned int nError = sub_0000000140B5E4B0(pThis->pStore, CopyOf(*pKey), Span_140B4D5D0{ nOffset, nSize }, pBuffer, &nRead);
    if (nError == 2 || nError == 3)
        return sub_0000000140B31BB0(nError);
    if (nError != 0)
    {
        {
            char szKey[0x21];
            Hex5(Bytes_4D5D0{ (const unsigned char*)pKey, 16 }, szKey, sizeof(szKey));
            sub_0000000140BD1C10("tact", 4, "<>", 0, "Failed to read file span from dynamic container using key %s. Error (%u): %s", szKey, nError, g_0000000141D1C710[nError]);
        }
        return sub_0000000140B31BB0(nError);
    }
    const unsigned int nGot = nRead;
    if (nGot < nSize)
    {
        char szText[0x21];
        Hex3(szText, *pKey);
        if (kLevel > 5)
            sub_0000000140BD1C10("tact", 1, "<>", 0, "%s", szText);
        pThis->RemoveSpan(pKey, nOffset + nGot, nSize - nGot);
        return 7;
    }
    return 0;
}
