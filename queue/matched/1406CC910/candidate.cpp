#include <new>
struct Allocator_140682150{virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
void* sub_00000001406732B0(void*,void*,void*); // 0x00000001406732B0
// iblis: differs the panel base is built through untyped pointers here, as in 0x1406BD2A0
extern const char g_0000000141746F68[]; // 0x0000000141746F68
extern const char g_00000001415F6C40[]; // 0x00000001415F6C40
extern const char g_000000014173D8F8[3]; // 0x000000014173D8F8

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

// The length of a string literal, or zero when it is empty.
template <unsigned long long N>
static inline unsigned long long Length_1406CC910(const char (&aText)[N])
{
    return aText[0] ? N - 1 : 0;
}

struct Base_1406CC910
{
    const void* pVtbl;
    char unknown8[0x558 - 8];
    Base_1406CC910(void* a, void* b) { sub_00000001406732B0(this, a, b); }
};

// A widget with four direction names.
struct Object_1406CC910 : Base_1406CC910
{
    void* p558;                             // 0x558
    void* p560;                             // 0x560
    void* p568;                             // 0x568
    void* p570;                             // 0x570
    String_140035890 tName;                 // 0x578
    String_140035890 tUp;                   // 0x5A0
    String_140035890 tDown;                 // 0x5C8
    String_140035890 tLeft;                 // 0x5F0
    String_140035890 tRight;                // 0x618

    Object_1406CC910(void* a, void* b) : Base_1406CC910(a, b)
    {
        pVtbl = g_0000000141746F68;
        p558 = nullptr;
        p560 = nullptr;
        p568 = nullptr;
        p570 = nullptr;
        sub_000000014005CDA0(&tName, g_00000001415F6C40, 0);
        sub_000000014005CDA0(&tUp, g_000000014173D8F8, Length_1406CC910(g_000000014173D8F8));
        sub_000000014005CDA0(&tDown, "down", 4);
        sub_000000014005CDA0(&tLeft, "left", 4);
        sub_000000014005CDA0(&tRight, "right", 5);
    }
};

// 0x00000001406CC910
Object_1406CC910* sub_00000001406CC910(void* pUnused, void* a, void* b)
{
    void* p = ((Allocator_140682150*)((char*)&g_0000000141A87F18))->Allocate(0x640, 4);
    return p ? new (p) Object_1406CC910(a, b) : nullptr;
}
