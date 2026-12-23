class Heap_140225C50
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Base_140225C50
{
    virtual void Slot0();
    char unk0x008[0x5D8 - 0x08];

    Base_140225C50(void* pFirst, void* pSecond);   // 0x00000001401F2DD0
};
struct Control_140225C50
{
    void* p00;
    char aData[0x228];

    Control_140225C50(const char* szName, void* pOwner);   // 0x00000001402256E0
};
// A string with a 16-byte inline buffer.
struct String_140225C50
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline String_140225C50()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000Full;
        pData[0] = 0;
    }
};
struct Object_140227350;
void sub_0000000140227350(Object_140227350* pObject);   // 0x0000000140227350

struct Object_140225C50 : Base_140225C50
{
    String_140225C50 tText;                 // 0x5D8
    void (*pfnDelete)(Object_140227350*);   // 0x600
    void* p608;                             // 0x608
    void* p610;                             // 0x610
    float f618;                             // 0x618
    Control_140225C50 tCount;               // 0x620

    void Slot0() override;                  // 0x00000001402259A0
    static void* operator new(unsigned long long nSize) noexcept
    {
        return ((Heap_140225C50*)((char*)&g_0000000141A87F18))->Alloc(nSize, 4);
    }

    __forceinline Object_140225C50(void* pFirst, void* pSecond)
        : Base_140225C50(pFirst, pSecond), pfnDelete(sub_0000000140227350), p608(nullptr), p610(nullptr), f618(0.2f), tCount("countText", this)
    {
    }
};

// Makes the object from the game heap: its base with the two arguments, an empty text, an owned pointer with its deleter
// and the count text's control.
// 0x0000000140225C50
Object_140225C50* sub_0000000140225C50(void* pOwner, void* pFirst, void* pSecond)
{
    return new Object_140225C50(pFirst, pSecond);
}
