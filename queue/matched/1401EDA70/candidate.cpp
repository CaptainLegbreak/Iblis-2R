#include <string.h>
#include <new>
#include <intrin.h>

struct Time_1401EDA70
{
    long long n;
};

struct IAllocator_1401EDA70
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_0000000141720ED0[];   // 0x0000000141720ED0
void* Object_14066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350

struct Base_1401EDA70
{
    const void* pVtbl;                      // 0x000
    char aBase[0x168 - 0x8];
    float f168;                             // 0x168
    float f16C;                             // 0x16C

    Base_1401EDA70(void* pFirst, void* pSecond) { Object_14066E350(this, pFirst, pSecond); }
};
// The widget's vtable goes in before the rest of its members are set. The barriers here and below are not original: they keep
// the stores in the order the original has them.
struct Widget_1401EDA70 : Base_1401EDA70
{
    Widget_1401EDA70(void* pFirst, void* pSecond) : Base_1401EDA70(pFirst, pSecond)
    {
        f168 = 5.0f;
        _ReadWriteBarrier();
        pVtbl = g_0000000141720ED0;
        _ReadWriteBarrier();
    }
};
struct Object_1401EDA70 : Widget_1401EDA70
{
    void* p170;                             // 0x170
    void* p178;                             // 0x178
    void* p180;                             // 0x180
    bool b188;                              // 0x188
    Time_1401EDA70 t190;                    // 0x190
    bool b198;                              // 0x198
    bool b199;                              // 0x199
    int n19C;                               // 0x19C
    Time_1401EDA70 t1A0;                    // 0x1A0
    long long nInterval;                    // 0x1A8
    void* p1B0;                             // 0x1B0
    void* p1B8;                             // 0x1B8
    void* p1C0;                             // 0x1C0
    void* p1C8;                             // 0x1C8

    Object_1401EDA70(void* pFirst, void* pSecond) : Widget_1401EDA70(pFirst, pSecond)
    {
        p170 = nullptr;
        _ReadWriteBarrier();
        p178 = nullptr;
        p180 = nullptr;
        b188 = true;
        f16C = 0.8f;
        memset(&t190, 0, sizeof(t190));
        b198 = false;
        b199 = false;
        n19C = 0;
        memset(&t1A0, 0, sizeof(t1A0));
        nInterval = 5000000000;
        _ReadWriteBarrier();
        p1B0 = nullptr;
        p1B8 = nullptr;
        p1C0 = nullptr;
        p1C8 = nullptr;
    }
};

// Allocates and constructs a 0x1D0-byte widget with a five-second interval from the shared allocator. Null when the allocation fails.
// 0x00000001401EDA70
Object_1401EDA70* sub_00000001401EDA70(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<IAllocator_1401EDA70*>((char*)&g_0000000141A87F18)->Alloc(0x1D0, 4);
    return pMemory ? new (pMemory) Object_1401EDA70(pFirst, pSecond) : nullptr;
}
