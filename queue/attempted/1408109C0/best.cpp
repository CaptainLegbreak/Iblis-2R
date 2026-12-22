// Text loader: parses an enum field. A leading name is looked up in the enum's table; otherwise a number is parsed and
// must be one of the table's values. Returns the characters used, or 0 after reporting the unexpected value.
extern "C" int __cdecl strncmp(const char* pLeft, const char* pRight, unsigned long long nCount);
extern "C" long _InterlockedIncrement(long volatile* pValue);
extern "C" long _InterlockedExchangeAdd(long volatile* pValue, long nAdd);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)

typedef void (*Free_00000001407EC470)(void* pMemory, int nFlags);
extern Free_00000001407EC470 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called through the same two-argument free hook signature as g_141DE7278

extern int g_0000000141D38140;   // 0x0000000141D38140
extern const unsigned short g_0000000141DE7530[];   // 0x0000000141DE7530

struct StringRep_1408109C0
{
    virtual ~StringRep_1408109C0();
    long nRefs;                             // 0x08
    char _unk0C[4];
    int nCapacity;                          // 0x10, negative: the text is on the heap
    char _unk14[0x0C];
    union
    {
        char aText[8];                      // 0x20
        char* pText;
    };
    const char* CStr() const { return nCapacity < 0 ? pText : aText; }
};
struct String_1407E4900
{
    StringRep_1408109C0* pRep;
    void* pSpare;

    struct Unbuilt {};
    String_1407E4900() : pRep(nullptr) {}
    explicit String_1407E4900(Unbuilt) {}
    String_1407E4900(const String_1407E4900& tOther) : pRep(tOther.pRep) { if (pRep) _InterlockedIncrement(&pRep->nRefs); }
    ~String_1407E4900()
    {
        StringRep_1408109C0* p = pRep;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            p->~StringRep_1408109C0();
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                sub_00000001407E3030(p, 0);
        }
    }
};
String_1407E4900* sub_00000001407E4980(String_1407E4900* pString, const char* pText, int nLength);   // 0x00000001407E4980
// iblis: differs returns the string it built (rax), which this caller reads

inline String_1407E4900 MakeString_1408109C0(const char* pText, int nLength)
{
    // 0x1407E4980 builds the string in place
    String_1407E4900 tTemp((String_1407E4900::Unbuilt()));
    return *sub_00000001407E4980(&tTemp, pText, nLength);
}

struct Result_14080C0B0
{
    int nCode;                              // 0x00
};
const char* sub_00000001407FE870(Result_14080C0B0* pResult, const char* szBegin, const char* szEnd);   // 0x00000001407FE870
void sub_000000014080C1A0(unsigned int* pFlags, const char* szText);   // 0x000000014080C1A0
void sub_0000000140806280(unsigned int* pFlags, void* p2, ...);   // 0x0000000140806280

struct EnumEntry_1408109C0
{
    const char* pName;                      // 0x00
    int nValue;                             // 0x08
};
struct EnumTable_1408109C0
{
    EnumEntry_1408109C0* pEntries;          // 0x00
    unsigned int nCount;                    // 0x08

    unsigned int FindName(const char* pName, unsigned int nLength) const
    {
        for (unsigned int i = 0; i < nCount; ++i)
        {
            if (!strncmp(pEntries[i].pName, pName, nLength))
                return i;
        }
        return g_0000000141D38140;
    }
    unsigned int FindValue(int nValue) const
    {
        for (unsigned int i = 0; i < nCount; ++i)
        {
            if (pEntries[i].nValue == nValue)
                return i;
        }
        return g_0000000141D38140;
    }
};

// 0x00000001408109C0
unsigned int sub_00000001408109C0(const char* pText, unsigned int nTextLength, int nValue, unsigned int* pFlags, int* pOut, const EnumTable_1408109C0* pTable)
{
    if (pTable)
    {
        unsigned int nNameLength = 0;
        while (pText[nNameLength] && (g_0000000141DE7530[(unsigned char)pText[nNameLength]] & 0x880))
            ++nNameLength;
        unsigned int nIndex = pTable->FindName(pText, nNameLength);
        if (nIndex != g_0000000141D38140)
        {
            *pOut = pTable->pEntries[nIndex].nValue;
            if (nNameLength)
                return nNameLength;
        }
    }
    unsigned int nUsed;
    const char* pEnd = sub_00000001407FE870(reinterpret_cast<Result_14080C0B0*>(pTable ? &nValue : pOut), pText, pText + nTextLength);
    if (pEnd)
        nUsed = (unsigned int)(pEnd - pText);
    else
    {
        sub_000000014080C1A0(pFlags, pText);
        nUsed = 0;
    }
    if (!pTable)
        return nUsed;
    if (nUsed)
    {
        unsigned int nIndex = pTable->FindValue(nValue);
        if (nIndex == g_0000000141D38140)
        {
            String_1407E4900 sName = MakeString_1408109C0(pText, nUsed);
            if (sName.pRep)
            {
                sub_0000000140806280(pFlags, (void*)"Text loader: Unexpected enum value: \"%s\"", sName.pRep->CStr());
                return 0;
            }
        }
        else
        {
            *pOut = nValue;
            return nUsed;
        }
    }
    sub_0000000140806280(pFlags, (void*)"Text loader: Unexpected enum value: \"%s\"", (const char*)nullptr);
    return 0;
}
