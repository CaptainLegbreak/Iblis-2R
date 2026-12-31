// iblis: std:c++17
extern "C" int __cdecl memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);
extern "C" unsigned long long __cdecl strlen(const char* sz);
#pragma intrinsic(strlen)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
char* sub_00000001401ED1C0(String_1400357E0* pString, char* pFirst, char* pLast);   // 0x00000001401ED1C0
// iblis: differs the same string structure under the name this unit uses for it

inline unsigned long long Length(const char* sz) { return *sz ? strlen(sz) : 0; }

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    String_1400357E0() { pData = aBuffer; nSize = 0; nCapacity = 15; bNotOwned = 1; *pData = 0; }
    String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    String_1400357E0(const char* sz) { sub_000000014005CDB0(this, sz, Length(sz)); }
    String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
    const char* c_str() const { return pData; }
    bool empty() const { return nSize == 0; }
    unsigned long long size() const { return nSize; }
    char* end() { return pData + nSize; }
    String_1400357E0 substr(unsigned long long nPos, const unsigned long long& nCount) const
    {
        return String_1400357E0(pData + nPos, nCount < nSize - nPos ? nCount : nSize - nPos);
    }
    __forceinline int Compare(const char* p, unsigned long long nOther) const
    {
        unsigned long long n = !(nOther < nSize) ? nSize : nOther;
        if (n)
        {
            const int nOrder = memcmp(pData, p, n);
            if (nOrder)
                return nOrder;
        }
        return (int)nSize - (int)nOther;
    }
    bool operator!=(const String_1400357E0& t) const { return Compare(t.pData, t.nSize) != 0; }
};

struct CVar_14075CF70
{
    String_1400357E0 tName;                 // 0x00
    String_1400357E0 tDefault;              // 0x28
    String_1400357E0 tHelp;                 // 0x50
    unsigned int nFlags;                    // 0x78
    int nRevision;                          // 0x7C
    float fMin;                             // 0x80
    float fMax;                             // 0x84
    String_1400357E0 tValue;                // 0x88

    String_1400357E0 HelpLine() const;
    String_1400357E0 FlagNames() const;
};
struct Buffer_140077640
{
    CVar_14075CF70** pData;                 // 0x00
    unsigned long long nCount;              // 0x08
};
Buffer_140077640* sub_000000014075CAD0();   // 0x000000014075CAD0
struct Arguments_14075CF70
{
    String_1400357E0* pData;                // 0x00
    unsigned long long nCount;              // 0x08
};

void sub_000000014009F9C0(const char* szFormat, ...);   // 0x000000014009F9C0
char* strchr(char* pString, int nCharacter);   // 0x00000001414E0E28
char* strstr(const char* pString, const char* pWanted);   // 0x00000001414E0EA8
// "None", from another unit: its length is known here but its text is not.
extern const char g_000000014162BE50[];   // 0x000000014162BE50

// The first line of the help text.
inline String_1400357E0 CVar_14075CF70::HelpLine() const
{
    const char* const pEnd = strchr(tHelp.pData, '\n');
    if (pEnd)
        return tHelp.substr(0, pEnd - tHelp.c_str());
    else
        return tHelp;
}
// The names of the flags that are set, or "None".
inline String_1400357E0 CVar_14075CF70::FlagNames() const
{
    const unsigned int n = nFlags;
    String_1400357E0 tNames;
    const String_1400357E0 tSeparator(" | ", 3);
    if (n & 1)
    {
        tNames.append("CVar_Persist", 12);
        tNames.append(tSeparator.pData, tSeparator.nSize);
    }
    if (n & 2)
    {
        tNames.append("CVar_ReadOnly", 13);
        tNames.append(tSeparator.pData, tSeparator.nSize);
    }
    if (n & 0x10000)
    {
        tNames.append("CVar_Modified", 13);
        tNames.append(tSeparator.pData, tSeparator.nSize);
    }
    if (!tNames.empty())
        sub_00000001401ED1C0(&tNames, tNames.end() - tSeparator.nSize, tNames.end());
    else
        tNames.assign(g_000000014162BE50, *g_000000014162BE50 ? 4 : 0);
    return tNames;
}

// The console's list of cvars: all of them, or those whose names begin with the text given; -v and -vv tell more of each.
// 0x000000014075CF70
void sub_000000014075CF70(const Arguments_14075CF70* pArguments)
{
    int nVerbose = 0;
    String_1400357E0 tFilter;
    for (unsigned long long i = 1; i < pArguments->nCount; ++i)
    {
        const String_1400357E0& tArgument = pArguments->pData[i];
        if (tArgument.empty())
            continue;
        if (tArgument.pData[0] == '-')
        {
            if (strstr(tArgument.c_str(), "-vv"))
                nVerbose = 2;
            else if (strstr(tArgument.c_str(), "-v"))
                nVerbose = 1;
        }
        else if (tFilter.empty())
            tFilter.assign(tArgument.pData, tArgument.nSize);
    }
    sub_000000014009F9C0("CVars:");
    Buffer_140077640* const pCVars = sub_000000014075CAD0();
    for (CVar_14075CF70 **p = pCVars->pData, **pEnd = pCVars->pData + pCVars->nCount; p != pEnd; ++p)
    {
        if (!tFilter.empty() && (*p)->tName.substr(0, tFilter.size()) != tFilter)
            continue;
        if (nVerbose > 0)
        {
            sub_000000014009F9C0("  %s : %s", (*p)->tName.c_str(), (*p)->HelpLine().c_str());
            sub_000000014009F9C0("    Current Value: %s", (*p)->tValue.c_str());
            sub_000000014009F9C0("    Default Value: %s", (*p)->tDefault.c_str());
            if (nVerbose > 1)
            {
                sub_000000014009F9C0("    Modification count: %d", (*p)->nRevision);
                sub_000000014009F9C0("    Flags: %s", (*p)->FlagNames().c_str());
                if ((*p)->fMin != (*p)->fMax)
                    sub_000000014009F9C0("    Range: [%f, %f]", (*p)->fMin, (*p)->fMax);
            }
        }
        else
            sub_000000014009F9C0("    %s : %s", (*p)->tName.c_str(), (*p)->tValue.c_str());
    }
}
