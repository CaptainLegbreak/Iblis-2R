// Returns the global init parameters as a list of name/value string pairs: here only the game version.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_000000014005D040
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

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
String_000000014005D040 sub_0000000140B4AD00(int nValue);   // 0x0000000140B4AD00
// iblis: differs other units use the hidden-return form void(String*,int); declared by value here so the result is a temporary moved from the return pointer, which the original does
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
// The name and value strings of one parameter; its destructor is 0x14005DA10.
struct Pair_000000014005DA10
{
    char aName[0x28];                           // 0x00
    char aValue[0x28];                          // 0x28
    Pair_000000014005DA10(const char* pName, unsigned long long nLength, String_000000014005D040&& tValue)
    {
        sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(aName), pName, nLength);
        new (aValue) String_000000014005D040(static_cast<String_000000014005D040&&>(tValue));
    }
    ~Pair_000000014005DA10();
};
void sub_000000014005DA10(Pair_000000014005DA10* pPair);   // 0x000000014005DA10
inline Pair_000000014005DA10::~Pair_000000014005DA10() { sub_000000014005DA10(this); }
struct Range_5EBA0
{
    const Pair_000000014005DA10* first;
    const Pair_000000014005DA10* last;
    explicit Range_5EBA0(const Pair_000000014005DA10& tOne) : first(&tOne), last(&tOne + 1) {}
};
struct Array_5EBA0;
Array_5EBA0* sub_000000014005EA80(Array_5EBA0* self, const Range_5EBA0* source);   // 0x000000014005EA80
extern unsigned char g_0000000141C78ABF;   // 0x0000000141C78ABF
// 0x00000001400716E0
Array_5EBA0* sub_00000001400716E0(Array_5EBA0* pResult)
{
    sub_000000014005EA80(pResult, &static_cast<const Range_5EBA0&>(Range_5EBA0(Pair_000000014005DA10("GlobalInitParams.GameVersion", 0x1C, sub_0000000140B4AD00(g_0000000141C78ABF)))));
    return pResult;
}
