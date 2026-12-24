// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern "C" unsigned long long strlen(const char*);
#pragma intrinsic(strlen)

struct StringView_1401A9400
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    template <int N>
    __forceinline StringView_1401A9400(const char (&t)[N]) : pData(t), nSize(*(const volatile char*)t ? N - 1 : 0) {}
    __forceinline explicit StringView_1401A9400(const char* p) : pData(p), nSize(strlen(p)) {}
    __forceinline explicit StringView_1401A9400(const char* p, int) : pData(p), nSize(*p ? strlen(p) : 0) {}
};

// A string with a 16-byte inline buffer; the capacity's top bit marks storage it doesn't own.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aInline[0x10];                     // 0x18

    __forceinline String_1400357E0() : pData(aInline), nSize(0)
    {
        *(unsigned long long*)((char*)this + 0x10) = 0x800000000000000Full;
        aInline[0] = 0;
    }
    __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    __forceinline String_1400357E0(const StringView_1401A9400& t);
};
void sub_000000014005CDB0(String_1400357E0* pThis, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

// The same string where its owner tests the capacity's sign.
struct Field_1401F1EC0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0x10];                     // 0x18

    __forceinline Field_1401F1EC0()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000Full;
        aInline[0] = 0;
    }
    __forceinline ~Field_1401F1EC0()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};


struct Message_1401F1EC0
{
    int nKind;                              // 0x00
    Field_1401F1EC0 tText;                  // 0x08
};

struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70
struct Key_140B97840;
struct TextView_140B97840;
struct Owner_140B97840
{
    void Queue(const Key_140B97840& tKey, const TextView_140B97840& tText);   // 0x0000000140B97840
};
__forceinline String_1400357E0::String_1400357E0(const StringView_1401A9400& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
// Shows a line in the chat, when there is one.
__forceinline void PostString_1401F1EC0(const String_1400357E0& tText)
{
    if (tText.nSize > 0)
    {
        Message_1401F1EC0 tMessage;
        tMessage.nKind = 10;
        ((Owner_140B97840*)((char*)sub_0000000140B8B7B0() + 0x50BAC0))->Queue(*(const Key_140B97840*)((Key_140B97840*)&tMessage), *(const TextView_140B97840*)((TextView_140B97840*)&tText));
    }
}
__forceinline const char* Localize_1401F1EC0(const StringView_1401A9400& tKey) { return (const char*)sub_0000000140477D70(&tKey); }

// Shows the localized text of a key in the chat.
// 0x00000001401F1EC0
void sub_00000001401F1EC0(const char* szKey)
{
    if (szKey && *szKey)
        PostString_1401F1EC0(StringView_1401A9400(Localize_1401F1EC0(StringView_1401A9400(szKey)), 0));
}
