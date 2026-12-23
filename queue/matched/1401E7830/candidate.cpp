extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
class Heap_1401E7830
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
extern const char g_00000001417208D0[];   // 0x00000001417208D0
// iblis: differs the class's virtual table: four functions, not text
void sub_000000014005F410(void* pMemory, int nSize);   // 0x000000014005F410
// iblis: differs the definition is recovered as void(); the sized delete takes the memory and its size
struct Widget_14066E3D0
{
    void* const* pVtbl;                     // 0x000
    char aUnknown008[0x51 - 0x08];
    bool bOpen;                             // 0x051
    char aUnknown052[0x168 - 0x52];

    ~Widget_14066E3D0();                    // 0x000000014066E3D0
};
struct sub_000000014005CBF0
{
    char aPad[0x28];

    ~sub_000000014005CBF0();                // 0x000000014005CBF0
};

void sub_00000001401619A0();   // 0x00000001401619A0
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415B0A60();   // 0x00000001415B0A60
struct Slot_00000001415B0A60
{
    char aData[0x1C8];
};
extern Slot_00000001415B0A60 g_0000000141F8A0E0[];   // 0x0000000141F8A0E0
struct Initializer_1401E7830
{
    Initializer_1401E7830()
    {
        sub_00000001401619A0();
        atexit(sub_00000001415B0A60);
    }
};
struct Widget;
void sub_00000001401EBD20(Widget* root);   // 0x00000001401EBD20

struct Object_1401E7830 : Widget_14066E3D0
{
    char aUnknown168[0x10];                 // 0x168
    sub_000000014005CBF0 aHandles[5];       // 0x178
    char aUnknown240[0x2B0 - 0x240];

    ~Object_1401E7830()
    {
        pVtbl = (void* const*)g_00000001417208D0;
        if (bOpen)
        {
            static Initializer_1401E7830 s_tInit;
            --*(int*)g_0000000141F8A0E0;
            sub_00000001401EBD20((Widget*)this);
        }
    }
};

// Scalar deleting destructor (compiler-made in the original): an open window is counted out and its state saved, then
// the five handles go (last first) and the base, and the memory when bit 0 of the flags is set.
// 0x00000001401E7830
void* sub_00000001401E7830(Object_1401E7830* pObject, unsigned int nFlags)
{
    pObject->~Object_1401E7830();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_1401E7830*)g_0000000141A87F18)->Free(pObject);
        else
            sub_000000014005F410(pObject, 0x2B0);
    }
    return pObject;
}
