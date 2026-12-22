// Returns a copy of the text with the blanks (and NULs) at both ends removed.
template <class T> struct OneMember { T v; };
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

struct StringView_141335AF0
{
    const char* pData;              // 0x00
    unsigned long long nSize;       // 0x08
};

void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
char* sub_00000001402318F0(String_140035890* pString, char* pFirst, char* pLast);   // 0x00000001402318F0
// iblis: differs The erase callee's string is this unit's full string layout.
bool sub_0000000141335AC0(char c);   // 0x0000000141335AC0

// 0x0000000141335AF0
String_140035890* sub_0000000141335AF0(String_140035890* pResult, const StringView_141335AF0* pText)
{
    String_140035890 tText;
    sub_000000014005CDA0(&tText, pText->pData, pText->nSize);
    OneMember<char*> pBegin = { tText.pData };
    char* pEnd = pBegin.v + tText.nSize;
    OneMember<char*> pLast = { pEnd };
    while (pLast.v != pBegin.v && !sub_0000000141335AC0(pLast.v[-1]))
        --pLast.v;
    sub_00000001402318F0(&tText, pLast.v, pEnd);
    char* pFirst = tText.pData;
    pEnd = tText.pData + tText.nSize;
    while (pFirst != pEnd && !sub_0000000141335AC0(*pFirst))
        ++pFirst;
    sub_00000001402318F0(&tText, tText.pData, pFirst);
    sub_000000014005CDA0(pResult, tText.pData, tText.nSize);
    if (!(tText.nCapacity & 0x8000000000000000ull))
    {
        char* pOld = tText.pData;
        sub_0000000140BB4BD0()->Free(pOld);
    }
    return pResult;
}
