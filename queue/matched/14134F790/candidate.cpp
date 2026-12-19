struct String_140035890;
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_14134F790
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit: inline storage, not owned
    char aInline[0x10];                     // 0x18
};

void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
void sub_000000014134FCF0(void* pThis, String_14134F790* pText);   // 0x000000014134FCF0

// Passes an empty string to 0x14134FCF0, then frees the string's storage if it owns any.
// 0x000000014134F790
void sub_000000014134F790(void* pThis)
{
    String_14134F790 tText;
    sub_000000014005CDA0(reinterpret_cast<String_140035890*>(&tText), g_00000001415F6C40, 0);
    sub_000000014134FCF0(pThis, &tText);
    if (!(tText.nCapacity & 0x8000000000000000))
    {
        char* pData = tText.pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
}
