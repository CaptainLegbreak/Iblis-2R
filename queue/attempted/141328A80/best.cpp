#pragma strict_gs_check(on)
void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
// iblis: differs FreeType prototype; this unit spells the record types its own way
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
struct sub_0000000140326C60_Stream;
sub_0000000140326C60_Stream* sub_0000000140326C60(sub_0000000140326C60_Stream* pThis, const char* pData, long long nCount, bool bUnused);   // 0x0000000140326C60
// iblis: differs test

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Text_141328A80
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the text is in the local buffer
    char aBuffer[16];                       // 0x18

    Text_141328A80(const char* szText, unsigned long long nLength) { sub_000000014005CDA0(this, szText, nLength); }
    ~Text_141328A80()
    {
        if (!(static_cast<unsigned long long>(nCapacity) & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Info_141328A80
{
    char unk0x000[0x178];
    const char* pSuffix;                    // 0x178
    unsigned long long nSuffixLength;       // 0x180
    char unk0x188[0x1A0 - 0x188];
    const char* pName;                      // 0x1A0
    unsigned long long nNameLength;         // 0x1A8
};

struct Owner_141328A80
{
    void* pVtable;                          // 0x00
    Info_141328A80* pInfo;                  // 0x08
};

// Writes the owner's name to the stream, followed by its suffix when asked.
template<class T> struct ParamHold { T v; ParamHold(T p) : v(p) {} };
// 0x0000000141328A80
void sub_0000000141328A80(Owner_141328A80* pThis, sub_0000000140326C60_Stream* pStream, const bool* pUnused, const bool* pWithSuffix)
{
    ParamHold<const bool*> t_pUnused(pUnused);
    bool bUnused = *t_pUnused.v;
    bool bWithSuffix = *pWithSuffix;
    Text_141328A80 tText(pThis->pInfo->pName, pThis->pInfo->nNameLength);
    if (bWithSuffix)
        sub_0000000140069E00(&tText, pThis->pInfo->pSuffix, pThis->pInfo->nSuffixLength);
    sub_0000000140326C60(pStream, tText.pData, tText.nSize, bUnused);
}
