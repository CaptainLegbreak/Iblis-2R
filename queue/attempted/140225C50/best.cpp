class Heap_140225C50
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
extern void* g_0000000141722678[];   // 0x0000000141722678
extern const char g_00000000C3ABA4F1[];   // 0x00000000C3ABA4F1

struct Base_140225C50
{
    void* pVtbl;                            // 0x000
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
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
};
struct Object_140227350;
void sub_000000014602E05E(Object_140227350* pObject);   // 0x000000014602E05E

struct Named_140225C50 : Base_140225C50
{
    __forceinline Named_140225C50(void* pFirst, void* pSecond) : Base_140225C50(pFirst, pSecond)
    {
        pVtbl = g_0000000141722678;
    }
};

struct Object_140225C50 : Named_140225C50
{
    String_140225C50 tText;                 // 0x5D8
    void (*pfnDelete)(Object_140227350*);   // 0x600
    void* p608;                             // 0x608
    void* p610;                             // 0x610
    float f618;                             // 0x618
    Control_140225C50 tCount;               // 0x620

    static void* operator new(unsigned long long nSize) noexcept
    {
        return ((Heap_140225C50*)g_0000000141A87F18)->Alloc(nSize, 4);
    }

    __forceinline Object_140225C50(void* pFirst, void* pSecond)
        : Named_140225C50(pFirst, pSecond), pfnDelete(sub_000000014602E05E), p608(nullptr), p610(nullptr), f618(0.2f), tCount(g_00000000C3ABA4F1, this)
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
