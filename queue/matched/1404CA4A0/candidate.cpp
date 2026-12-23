#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string with a 256-character local buffer; the capacity's top bit marks a buffer it does not own.
struct String_140035890 {char* pData;unsigned long long nSize;unsigned long long nCapacity:63;unsigned long long bNotOwned:1;};
struct LongText_1404CA4A0 : String_140035890
{
    char aBuffer[0x100];

    ~LongText_1404CA4A0()
    {
        if (!bNotOwned)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
String_140035890* sub_000000014008D920(String_140035890* pString, const char* pText);   // 0x000000014008D920

struct String_14008D9D0:String_140035890 {char local[16];};
String_14008D9D0* sub_000000014008D9D0(String_14008D9D0* p,String_140035890* q);   // 0x000000014008D9D0

// The same string as the optional holds it: negative capacity marks the local buffer.
struct LongString_14008DFC0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x100];                    // 0x18
};

struct OptionalString_14008DFC0
{
    LongString_14008DFC0 tValue;            // 0x00
    bool bHasValue;                         // 0x118

    explicit OptionalString_14008DFC0(LongText_1404CA4A0&& tText) : bHasValue(true)
    {
        sub_000000014008D9D0(reinterpret_cast<String_14008D9D0*>(&tValue), &tText);
    }
    ~OptionalString_14008DFC0()
    {
        if (bHasValue && tValue.nCapacity >= 0)
        {
            void* pMemory = tValue.pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        bHasValue = false;
    }
};
void sub_000000014008DFC0(OptionalString_14008DFC0* pLeft, OptionalString_14008DFC0* pRight);   // 0x000000014008DFC0

extern void* g_0000000141E15830;   // 0x0000000141E15830
// iblis: differs the optional text this setter swaps into (one other unit declares only its address)

struct Owner_1404CA4A0
{
    OptionalString_14008DFC0* SetText(const char* szText);
};

// Sets the global optional text to a copy of the given text (by swapping in a new one) and returns it.
// 0x00000001404CA4A0
OptionalString_14008DFC0* Owner_1404CA4A0::SetText(const char* szText)
{
    LongText_1404CA4A0 tText;
    sub_000000014008D920(&tText, szText);
    OptionalString_14008DFC0 tNew(static_cast<LongText_1404CA4A0&&>(tText));
    sub_000000014008DFC0(&tNew, (OptionalString_14008DFC0*)&g_0000000141E15830);
    return ((OptionalString_14008DFC0*)&g_0000000141E15830);
}
