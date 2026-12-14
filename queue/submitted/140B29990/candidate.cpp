typedef unsigned long long size_t;

extern void* g_0000000141DEB0B8;   // 0x0000000141DEB0B8

void sub_0000000140B29780();   // 0x0000000140B29780
void* sub_0000000140B751A0(void* pContext, void* pSlot, void* pData, size_t nOffset, int nSize, void (*pfnCallback)(), void* pUser);   // 0x0000000140B751A0

struct Span_140B29990
{
    void* pData;                        // 0x00
    size_t nSize;                       // 0x08
};

struct Writer_140B29990
{
    char unk0x000[0x138];
    char tSlot[0x8];                    // 0x138
    size_t nOffset;                     // 0x140

    Span_140B29990 Append(void* pData, size_t nSize, void* pUnused, void* pUser);
};

// 0x0000000140B29990
Span_140B29990 Writer_140B29990::Append(void* pData, size_t nSize, void* pUnused, void* pUser)
{
    Span_140B29990 tResult;
    tResult.pData = sub_0000000140B751A0(g_0000000141DEB0B8, tSlot, pData, nOffset, static_cast<int>(nSize), pUser ? sub_0000000140B29780 : 0, pUser);
    nOffset += nSize;
    tResult.nSize = nSize;
    return tResult;
}
