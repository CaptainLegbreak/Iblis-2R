#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with a 256-character local buffer; the capacity's top bit marks a buffer it does not own.
struct String_1400357E0 {char* pData;unsigned long long nSize;unsigned long long nCapacity:63;unsigned long long bNotOwned:1;};
struct LongText_14047E070 : String_1400357E0
{
    char aBuffer[0x100];

    ~LongText_14047E070()
    {
        if (!bNotOwned)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
String_1400357E0* sub_000000014007E230(String_1400357E0* pString, const char* pText);   // 0x000000014007E230

struct String_14007E2E0:String_1400357E0 {char local[16];};
String_14007E2E0* sub_000000014007E2E0(String_14007E2E0* p,String_1400357E0* q);   // 0x000000014007E2E0

// The same string as the optional holds it: negative capacity marks the local buffer.
struct LongString_14007E540
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x100];                    // 0x18
};

struct OptionalString_14007E540
{
    LongString_14007E540 tValue;            // 0x00
    bool bHasValue;                         // 0x118

    explicit OptionalString_14007E540(LongText_14047E070&& tText) : bHasValue(true)
    {
        sub_000000014007E2E0(reinterpret_cast<String_14007E2E0*>(&tValue), &tText);
    }
    ~OptionalString_14007E540()
    {
        if (bHasValue && tValue.nCapacity >= 0)
        {
            void* pMemory = tValue.pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        bHasValue = false;
    }
};
void sub_000000014007E540(OptionalString_14007E540* pLeft, OptionalString_14007E540* pRight);   // 0x000000014007E540

extern OptionalString_14007E540 g_0000000141D265B0;   // 0x0000000141D265B0

struct Owner_14047E070
{
    OptionalString_14007E540* SetText(const char* szText);
};

// Sets the global optional text to a copy of the given text (by swapping in a new one) and returns it.
// 0x000000014047E070
OptionalString_14007E540* Owner_14047E070::SetText(const char* szText)
{
    LongText_14047E070 tText;
    sub_000000014007E230(&tText, szText);
    OptionalString_14007E540 tNew(static_cast<LongText_14047E070&&>(tText));
    sub_000000014007E540(&tNew, &g_0000000141D265B0);
    return &g_0000000141D265B0;
}
