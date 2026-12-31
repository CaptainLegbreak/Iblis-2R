struct Argument_140B56DB0
{
    const void* pValue;                     // 0x00
    unsigned long long (*pfnFormat)(char* pTo, unsigned long long nCapacity, const void* pValue, const char* pOptions);   // 0x08
};
unsigned long long sub_0000000140B56DB0(char* pTo, unsigned long long nCapacity, const char* pFormat, const Argument_140B56DB0* pArguments, unsigned long long nArguments);   // 0x0000000140B56DB0
void sub_00000001413B2760(void* p0, void* p1, void** p2);   // 0x00000001413B2760
void sub_00000001413B2770(char* pBuffer, unsigned long long nSize, const unsigned* pValue);   // 0x00000001413B2770
void sub_00000001413B27A0();   // 0x00000001413B27A0

// Which Windows this is.
struct System_1413B2200
{
    int nKind;                              // 0x00
    unsigned int nMajor;                    // 0x04
    unsigned int nMinor;                    // 0x08
    unsigned int n0C;                       // 0x0C
    unsigned int nBuild;                    // 0x10
    bool bServer;                           // 0x14
    bool bWine;                             // 0x15
    char szServicePack[0x80];               // 0x16
};
typedef unsigned long long (*FormatFunction)(char* pTo, unsigned long long nCapacity, const void* pValue, const char* pOptions);
template <class T> static inline Argument_140B56DB0 MakeArgument(const T* const& p) { Argument_140B56DB0 t = { &p, (FormatFunction)&sub_00000001413B2760 }; return t; }
static inline Argument_140B56DB0 MakeArgument(const unsigned int& n) { Argument_140B56DB0 t = { &n, (FormatFunction)&sub_00000001413B2770 }; return t; }
template <int N> static inline Argument_140B56DB0 MakeArgument(const char (&a)[N]) { Argument_140B56DB0 t = { &a, (FormatFunction)&sub_00000001413B27A0 }; return t; }

template <class... T> static inline unsigned long long Format(char* pTo, unsigned long long nCapacity, const char* pFormat, const T&... tValues)
{
    const Argument_140B56DB0 aArguments[sizeof...(T) + 1] = { MakeArgument(tValues)... };
    return sub_0000000140B56DB0(pTo, nCapacity, pFormat, aArguments, sizeof...(T));
}

static inline const char* GetName(const System_1413B2200& t)
{
    if (t.bServer)
    {
        if (t.nMajor == 6)
        {
            if (t.nMinor == 1)
                return "Windows Server 2008 R2";
            if (t.nMinor == 2)
                return "Windows Server 2012";
            if (t.nMinor == 3)
                return "Windows Server 2012 R2";
        }
        else if (t.nMajor == 10 && t.nMinor == 0 && t.nBuild <= 14393)
            return "Windows Server 2016";
        else if (t.nMajor == 10 && t.nMinor == 0 && t.nBuild <= 17763)
            return "Windows Server 2019";
        return "Windows Server";
    }
    if (t.nMajor == 6)
    {
        if (t.nMinor == 1)
            return "Windows 7";
        if (t.nMinor == 2)
            return "Windows 8";
        if (t.nMinor == 3)
            return "Windows 8.1";
        if (t.nMinor == 4)
            return "Windows 10 Beta";
    }
    else if (t.nMajor == 10 && t.nMinor == 0)
        return "Windows 10";
    return "Windows";
}

// Writes the name and version of Windows as one text.
// 0x00000001413B2200
unsigned long long sub_00000001413B2200(char* pTo, unsigned long long nCapacity, const System_1413B2200& t)
{
    const char* const szName = GetName(t);
    const char* const szWine = t.bWine ? " (wine emulation)" : "";
    const char* const szSpace = !t.szServicePack[0] ? "" : " ";
    return Format(pTo, nCapacity, "{} {}{}({}.{}.{}){}", szName, t.szServicePack, szSpace, t.nMajor, t.nMinor, t.nBuild, szWine);
}
