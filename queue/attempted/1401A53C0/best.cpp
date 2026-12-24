extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
class Heap_1401A53C0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* const g_00000001416349F0[];   // 0x00000001416349F0
void sub_0000000140063C80(void* pMemory, int nSize);   // 0x0000000140063C80
// iblis: differs the definition is recovered as void(); the sized delete takes the memory and its size
struct Widget_1405FEA90
{
    void* const* pVtbl;                     // 0x000
    char aUnknown008[0x51 - 0x08];
    bool bOpen;                             // 0x051
    char aUnknown052[0x168 - 0x52];

    ~Widget_1405FEA90();                    // 0x00000001405FEA90
};
struct sub_000000014005CC00
{
    char aPad[0x28];

    ~sub_000000014005CC00();                // 0x000000014005CC00
};

void sub_0000000140135760();   // 0x0000000140135760
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415222E0();   // 0x00000001415222E0
struct Slot_00000001415222E0
{
    char aData[0x1C8];
};
extern Slot_00000001415222E0 g_0000000141E9ACD0[];   // 0x0000000141E9ACD0
struct Initializer_1401A53C0
{
    Initializer_1401A53C0()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
    }
};
struct Widget;
void sub_00000001401A9750(Widget* root);   // 0x00000001401A9750

struct Object_1401A53C0 : Widget_1405FEA90
{
    char aUnknown168[0x10];                 // 0x168
    sub_000000014005CC00 aHandles[5];       // 0x178
    char aUnknown240[0x2B0 - 0x240];

    ~Object_1401A53C0()
    {
        pVtbl = g_00000001416349F0;
        if (bOpen)
        {
            static Initializer_1401A53C0 s_tInit;
            --*(int*)g_0000000141E9ACD0;
            sub_00000001401A9750((Widget*)this);
        }
    }
};

// Scalar deleting destructor (compiler-made in the original): an open window is counted out and its state saved, then
// the five handles go (last first) and the base, and the memory when bit 0 of the flags is set.
// 0x00000001401A53C0
void* sub_00000001401A53C0(Object_1401A53C0* pObject, unsigned int nFlags)
{
    pObject->~Object_1401A53C0();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_1401A53C0*)((char*)&g_0000000141998D18))->Free(pObject);
        else
            sub_0000000140063C80(pObject, 0x2B0);
    }
    return pObject;
}
