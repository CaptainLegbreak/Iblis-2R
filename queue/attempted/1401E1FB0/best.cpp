class Heap_1401E1FB0
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Base_1401E1FB0
{
    virtual void Slot0();
    char unk0x008[0x5D8 - 0x08];

    Base_1401E1FB0(void* pFirst, void* pSecond);   // 0x00000001401B06B0
};
struct Control_1401E1FB0
{
    void* p00;
    char aData[0x228];

    Control_1401E1FB0(const char* szName, void* pOwner);   // 0x00000001401E1A40
};
// A string with a 16-byte inline buffer.
struct String_1401E1FB0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline String_1401E1FB0()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000Full;
        pData[0] = 0;
    }
};
struct Object_140227350;
void sub_0000000140227350(Object_140227350* pObject);   // 0x0000000140227350

struct Object_1401E1FB0 : Base_1401E1FB0
{
    String_1401E1FB0 tText;                 // 0x5D8
    void (*pfnDelete)(Object_140227350*);   // 0x600
    void* p608;                             // 0x608
    void* p610;                             // 0x610
    float f618;                             // 0x618
    Control_1401E1FB0 tCount;               // 0x620

    void Slot0() override;                  // 0x00000001401E1D00
    static void* operator new(unsigned long long nSize) noexcept
    {
        return ((Heap_1401E1FB0*)((char*)&g_0000000141998D18))->Alloc(nSize, 4);
    }

    __forceinline Object_1401E1FB0(void* pFirst, void* pSecond)
        : Base_1401E1FB0(pFirst, pSecond), pfnDelete(sub_0000000140227350), p608(nullptr), p610(nullptr), f618(0.2f), tCount("countText", this)
    {
    }
};

// Makes the object from the game heap: its base with the two arguments, an empty text, an owned pointer with its deleter
// and the count text's control.
// 0x00000001401E1FB0
Object_1401E1FB0* sub_00000001401E1FB0(void* pOwner, void* pFirst, void* pSecond)
{
    return new Object_1401E1FB0(pFirst, pSecond);
}
