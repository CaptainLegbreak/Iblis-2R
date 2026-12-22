#include <initializer_list>
// Returns the TACT allocation statistics (total size and count) as a list of name/value string pairs.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct String_000000014005D060
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    String_000000014005D060(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), pText, nLength);
    }
    String_000000014005D060(String_000000014005D060&& other);   // 0x000000014005D060
    ~String_000000014005D060()
    {
        if (!bNotOwned)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
String_000000014005D060 sub_0000000140BC5440(unsigned long long nValue);   // 0x0000000140BC5440
// iblis: differs other units use the hidden-return form; declared by value here so the result is a temporary moved from the return pointer, which the original does
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
// The name and value strings of one parameter; its destructor is 0x14005DA30.
struct Pair_000000014005DA30
{
    char aName[0x28];                           // 0x00
    char aValue[0x28];                          // 0x28
    Pair_000000014005DA30(const char* pName, unsigned long long nLength, String_000000014005D060&& tValue)
    {
        sub_000000014005CDA0(reinterpret_cast<String_140035890*>(aName), pName, nLength);
        new (aValue) String_000000014005D060(static_cast<String_000000014005D060&&>(tValue));
    }
    ~Pair_000000014005DA30();
};
void sub_000000014005DA30(Pair_000000014005DA30* pPair);   // 0x000000014005DA30
inline Pair_000000014005DA30::~Pair_000000014005DA30() { sub_000000014005DA30(this); }
struct Range_5EBA0
{
    const Pair_000000014005DA30* first;
    const Pair_000000014005DA30* last;
    Range_5EBA0(std::initializer_list<Pair_000000014005DA30> tList) : first(tList.begin()), last(tList.end()) {}
};
struct Array_5EBA0;
Array_5EBA0* sub_000000014005EBA0(Array_5EBA0* self, const Range_5EBA0* source);   // 0x000000014005EBA0
struct AllocationStats_140067CD0
{
    unsigned long long nSize;               // 0x00
    unsigned long long nCount;              // 0x08
};
extern AllocationStats_140067CD0 g_0000000141E53740;   // 0x0000000141E53740

// 0x0000000140067CD0
Array_5EBA0* sub_0000000140067CD0(Array_5EBA0* pResult)
{
    AllocationStats_140067CD0 tStats = g_0000000141E53740;
    sub_000000014005EBA0(pResult, &static_cast<const Range_5EBA0&>(Range_5EBA0({
        Pair_000000014005DA30("tact.allocationSize", 0x13, sub_0000000140BC5440(tStats.nSize)),
        Pair_000000014005DA30("tact.allocationCount", 0x14, sub_0000000140BC5440(tStats.nCount)) })));
    return pResult;
}
