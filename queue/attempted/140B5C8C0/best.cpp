// 0x0000000140B5C8C0  write the 16 reconstruction headers of one block

struct Span_0000000140B5C8C0
{
    unsigned long long nOffset;
    unsigned int nSize;
};


struct Header_0000000140B5C8C0 { unsigned char raw[0x1E]; };
struct Item_0000000140B5C8C0 { unsigned char raw[0x10]; };

bool sub_0000000140B65140(Header_0000000140B5C8C0* pOut, int nUnused, const Item_0000000140B5C8C0* pItem,
                          const Span_0000000140B5C8C0* pSpan, bool bFlag);   // 0x0000000140B65140
int sub_0000000140B64990(void* pStore, const void* pData, unsigned long long nOffset, unsigned int nSize);   // 0x0000000140B64990
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

struct Writer_0000000140B5C8C0
{
    unsigned char pad0[0x68];
    bool bOpen;
    unsigned char pad69[0xA28 - 0x69];
    void* pStore;
};

// 0x0000000140B5C8C0
int sub_0000000140B5C8C0(Writer_0000000140B5C8C0* p, unsigned int nIndex, const Item_0000000140B5C8C0* pItems)
{
    if (!p || !p->bOpen)
        return 6;

    unsigned long long nBase = (unsigned long long)nIndex << 30;
    Header_0000000140B5C8C0 aHeader[16];
    for (unsigned int i = 0; i < 16; ++i)
    {
        Span_0000000140B5C8C0 span;
        span.nOffset = nBase + i * 0x1E;
        span.nSize = 0x1E;
        if (!sub_0000000140B65140(&aHeader[i], 0, &pItems[i], &span, true))
        {
            sub_0000000140BD1C10("casc", 4, "", 0, "Failed to serialize reconstruction header.");
            return 1;
        }
    }
    return sub_0000000140B64990(p->pStore, aHeader, nBase, sizeof(aHeader));
}
