// Returns the console's start parameters as a list of name/value string pairs: the program's path, and its arguments
// joined with a blank after each one ("N/A" when there are none).
// iblis: std:c++17
#include <initializer_list>
extern "C" unsigned long long strlen(const char* szText);
#pragma intrinsic(strlen)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

inline unsigned long long TextLength(const char* szText)
{
    return *szText ? strlen(szText) : 0;
}

struct String_000000014005D040
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    String_000000014005D040()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 15;
        bNotOwned = 1;
        aBuffer[0] = 0;
    }
    String_000000014005D040(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), pText, nLength);
    }
    String_000000014005D040(String_000000014005D040&& other);   // 0x000000014005D040
    ~String_000000014005D040()
    {
        if (!bNotOwned)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Pair_000000014005DA10;
void sub_000000014005DA10(Pair_000000014005DA10* pPair);   // 0x000000014005DA10

// The name and value strings of one parameter; its destructor is 0x14005DA10.
struct Pair_000000014005DA10
{
    char aName[0x28];                           // 0x00
    char aValue[0x28];                          // 0x28
    Pair_000000014005DA10(const char* pName, unsigned long long nLength, const char* const& szValue)
    {
        sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(aName), pName, nLength);
        sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(aValue), szValue, TextLength(szValue));
    }
    Pair_000000014005DA10(const char* pName, unsigned long long nLength, String_000000014005D040&& tValue)
    {
        sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(aName), pName, nLength);
        new (aValue) String_000000014005D040(static_cast<String_000000014005D040&&>(tValue));
    }
    ~Pair_000000014005DA10() { sub_000000014005DA10(this); }
};

struct Range_5EBA0;
struct Array_5EBA0;
Array_5EBA0* sub_000000014005EA80(Array_5EBA0* self, const Range_5EBA0* source);   // 0x000000014005EA80
// iblis: differs the range is a std::initializer_list of the pairs

inline Array_5EBA0* MakeArray(Array_5EBA0* pResult, std::initializer_list<Pair_000000014005DA10> tPairs)
{
    return sub_000000014005EA80(pResult, reinterpret_cast<const Range_5EBA0*>(&tPairs));
}

struct CommandLine_14005D7D0
{
    const char** ppArguments;       // 0x00
    int nArguments;                 // 0x08
};

// 0x000000014005D7D0
Array_5EBA0* sub_000000014005D7D0(CommandLine_14005D7D0* pCommandLine, Array_5EBA0* pResult)
{
    String_000000014005D040 sArguments;
    for (int i = 1; i < pCommandLine->nArguments; ++i)
    {
        const char* szArgument = pCommandLine->ppArguments[i];
        reinterpret_cast<String_1400357E0&>(sArguments).append(szArgument, TextLength(szArgument));
        reinterpret_cast<String_1400357E0&>(sArguments).append(" ", 1);
    }
    MakeArray(pResult, {
        Pair_000000014005DA10("Console.ExecutablePath", 0x16, pCommandLine->ppArguments[0]),
        Pair_000000014005DA10("Console.Arguments", 0x11, !sArguments.nSize
            ? static_cast<String_000000014005D040&&>(String_000000014005D040("N/A", 3))
            : static_cast<String_000000014005D040&&>(String_000000014005D040(sArguments.pData, sArguments.nSize))) });
    return pResult;
}
