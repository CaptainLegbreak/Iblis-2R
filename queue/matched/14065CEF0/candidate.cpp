#include <new>
struct Allocator_1406127A0{virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
void* sub_0000000140603A00(void*,void*,void*); // 0x0000000140603A00
// iblis: differs the panel base is built through untyped pointers here, as in 0x14064DAF0
extern const char g_000000014165A360[]; // 0x000000014165A360
extern const char g_0000000141568C30[]; // 0x0000000141568C30
extern const char g_0000000141650D0C[3]; // 0x0000000141650D0C

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

// The length of a string literal, or zero when it is empty.
template <unsigned long long N>
static inline unsigned long long Length_14065CEF0(const char (&aText)[N])
{
    return aText[0] ? N - 1 : 0;
}

struct Base_14065CEF0
{
    const void* pVtbl;
    char unknown8[0x558 - 8];
    Base_14065CEF0(void* a, void* b) { sub_0000000140603A00(this, a, b); }
};

// A widget with four direction names.
struct Object_14065CEF0 : Base_14065CEF0
{
    void* p558;                             // 0x558
    void* p560;                             // 0x560
    void* p568;                             // 0x568
    void* p570;                             // 0x570
    String_1400357E0 tName;                 // 0x578
    String_1400357E0 tUp;                   // 0x5A0
    String_1400357E0 tDown;                 // 0x5C8
    String_1400357E0 tLeft;                 // 0x5F0
    String_1400357E0 tRight;                // 0x618

    Object_14065CEF0(void* a, void* b) : Base_14065CEF0(a, b)
    {
        pVtbl = g_000000014165A360;
        p558 = nullptr;
        p560 = nullptr;
        p568 = nullptr;
        p570 = nullptr;
        sub_000000014005CDB0(&tName, g_0000000141568C30, 0);
        sub_000000014005CDB0(&tUp, g_0000000141650D0C, Length_14065CEF0(g_0000000141650D0C));
        sub_000000014005CDB0(&tDown, "down", 4);
        sub_000000014005CDB0(&tLeft, "left", 4);
        sub_000000014005CDB0(&tRight, "right", 5);
    }
};

// 0x000000014065CEF0
Object_14065CEF0* sub_000000014065CEF0(void* pUnused, void* a, void* b)
{
    void* p = ((Allocator_1406127A0*)((char*)&g_0000000141998D18))->Allocate(0x640, 4);
    return p ? new (p) Object_14065CEF0(a, b) : nullptr;
}
