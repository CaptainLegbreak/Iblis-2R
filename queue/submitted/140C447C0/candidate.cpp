// Scalar deleting destructor: a visible object leaves the count of open ones, then the array, the 7 members and the base
// are destroyed and the object is freed when asked.
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
struct Slot_00000001415222E0
{
    char aData[0x1C8];
};
void sub_0000000140135760();   // 0x0000000140135760
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415222E0();   // 0x00000001415222E0
extern Slot_00000001415222E0 g_0000000141E9ACD0[];   // 0x0000000141E9ACD0
struct Initializer_140C447C0
{
    Initializer_140C447C0()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
    }
};

class Heap_140C447C0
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

void sub_0000000140063C80(void* pMemory, unsigned long long nSize);   // 0x0000000140063C80
// iblis: differs the stub definition takes no parameters; this caller passes the object and its size

struct Widget_1405FEA90
{
    virtual ~Widget_1405FEA90();   // 0x00000001405FEA90
    char pad08[0x51 - 0x08];
    bool visible;                   // 0x51
    char pad52[0x168 - 0x52];
};

struct Elem_140C447C0
{
    char aPad[0x190];
    ~Elem_140C447C0();   // 0x0000000140C44970
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Array_140C447C0
{
    void* pData;                    // 0x00
    unsigned long long nCount;      // 0x08
    long long nCapacity;            // 0x10

    __forceinline ~Array_140C447C0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};
extern const char g_00000001416A8728[];   // 0x00000001416A8728

struct Obj_140C447C0 : Widget_1405FEA90
{
    Elem_140C447C0 aItems[7];       // 0x168
    char aUnknownC58[0x48];
    Array_140C447C0 tArray;         // 0xCA0
    char aTail[0x10];

    __forceinline ~Obj_140C447C0()
    {
        *reinterpret_cast<const void**>(this) = g_00000001416A8728;
        if (visible)
        {
            static Initializer_140C447C0 s_tInit;
            --*reinterpret_cast<int*>(g_0000000141E9ACD0);
        }
    }
};

// 0x0000000140C447C0
void* sub_0000000140C447C0(Obj_140C447C0* pObject, unsigned int nFlags)
{
    pObject->Obj_140C447C0::~Obj_140C447C0();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_140C447C0*)((char*)&g_0000000141998D18))->Free(pObject);
        else
            sub_0000000140063C80(pObject, 0xcc8);
    }
    return pObject;
}
