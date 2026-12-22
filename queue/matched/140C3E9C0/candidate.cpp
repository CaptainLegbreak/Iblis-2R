// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern "C" unsigned long long strlen(const char*);
#pragma intrinsic(strlen)

inline unsigned long long Length(const char* p)
{
    if (*p)
        return strlen(p);
    return 0;
}
struct StringView_1401EB9D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    template <int N>
    __forceinline StringView_1401EB9D0(const char (&t)[N]) : pData(t), nSize(*(const volatile char*)t ? N - 1 : 0) {}
    __forceinline explicit StringView_1401EB9D0(const char* p) : pData(p), nSize(strlen(p)) {}
    __forceinline explicit StringView_1401EB9D0(const char* p, int) : pData(p), nSize(Length(p)) {}
};

// A string with a 16-byte inline buffer; the capacity's top bit marks storage it doesn't own.
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aInline[0x10];                     // 0x18

    __forceinline String_140035890() : pData(aInline), nSize(0)
    {
        *(unsigned long long*)((char*)this + 0x10) = 0x800000000000000Full;
        aInline[0] = 0;
    }
    __forceinline ~String_140035890()
    {
        if (!bNotOwned)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
    __forceinline String_140035890(const StringView_1401EB9D0& t);
};
void sub_000000014005CDA0(String_140035890* pThis, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

// The same string where its owner tests the capacity's sign.
struct Field_140C3E9C0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0x10];                     // 0x18

    __forceinline Field_140C3E9C0()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000Full;
        aInline[0] = 0;
    }
    __forceinline ~Field_140C3E9C0()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};


struct Message_140C3E9C0
{
    int nKind;                              // 0x00
    Field_140C3E9C0 tText;                  // 0x08
};

struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50
struct Key_140C12500;
struct TextView_140C12500;
struct Owner_140C12500
{
    void Queue(const Key_140C12500& tKey, const TextView_140C12500& tText);   // 0x0000000140C12500
};
__forceinline String_140035890::String_140035890(const StringView_1401EB9D0& t) { sub_000000014005CDA0(this, t.pData, t.nSize); }
// Shows a line in the chat, when there is one.
__forceinline void PostString_140C3E9C0(const String_140035890& tText)
{
    if (tText.nSize > 0)
    {
        Message_140C3E9C0 tMessage;
        tMessage.nKind = 10;
        reinterpret_cast<Owner_140C12500*>((char*)sub_0000000140C062C0() + 0x50BAC0)->Queue(reinterpret_cast<const Key_140C12500&>(tMessage), reinterpret_cast<const TextView_140C12500&>(tText));
    }
}
__forceinline const char* Localize_140C3E9C0(const StringView_1401EB9D0& tKey) { return (const char*)sub_00000001404C3C50(&tKey); }

struct Options_140C3E9C0
{
    char unk0x000000[0x512B68];
    unsigned int nFlags;                    // 0x512B68

    bool IsOn() const { return (nFlags & 1) != 0; }
    void Set(bool b) { nFlags = b ? nFlags | 1 : nFlags & ~1u; }
};

// Turns the chat option over and says in the chat which way it is now.
// 0x0000000140C3E9C0
void sub_0000000140C3E9C0()
{
    const bool bOn = !reinterpret_cast<Options_140C3E9C0*>(sub_0000000140C062C0())->IsOn();
    reinterpret_cast<Options_140C3E9C0*>(sub_0000000140C062C0())->Set(bOn);
    PostString_140C3E9C0(StringView_1401EB9D0(Localize_140C3E9C0(StringView_1401EB9D0(bOn ? "D2CommandsResponseD2NotifyDisabled" : "D2CommandsResponseD2NotifyEnabled", 0)), 0));
}
