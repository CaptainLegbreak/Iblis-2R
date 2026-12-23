class Heap_14018B6C0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* pMemory);
};
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
void sub_000000014005F410(void* pMemory, int nSize);   // 0x000000014005F410
// iblis: differs the definition is recovered as void(); the sized delete takes the memory and its size
void sub_000000014066E3D0(void* pThis);   // 0x000000014066E3D0
// iblis: differs the base Widget_14066E3D0 destructor, called here as a plain function on the object
struct sub_000000014005CBF0_Handle;
void sub_000000014005CBF0(sub_000000014005CBF0_Handle* pThis);   // 0x000000014005CBF0

struct String_140CCBC60
{
    char aData[0x28];

    ~String_140CCBC60() { sub_000000014005CBF0((sub_000000014005CBF0_Handle*)this); }
};

struct Vector_140CCBC60
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative: the storage is not owned

    ~Vector_140CCBC60()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

extern void* g_00000001417970B8[];   // 0x00000001417970B8

struct Base_140CCBC60
{
    void** pVtbl;                           // 0x000
    char aUnk008[0x188];
    ~Base_140CCBC60() { sub_000000014066E3D0(this); }
};

struct Object_140CCBC60 : Base_140CCBC60
{
    String_140CCBC60 aFirst[8];             // 0x190
    String_140CCBC60 aSecond[8];            // 0x2D0
    String_140CCBC60 aThird[8];             // 0x410
    String_140CCBC60 aFourth[8];            // 0x550
    String_140CCBC60 aFifth[8];             // 0x690
    char aUnk7D0[0x898 - 0x7D0];
    Vector_140CCBC60 tItems;                // 0x898
    char aUnk8B0[0x908 - 0x8B0];

    ~Object_140CCBC60() { pVtbl = g_00000001417970B8; }
};

// Scalar deleting destructor (compiler-made in the original): frees the vector and five arrays of eight strings, runs the
// base destructor, then frees when bit 0 of the flags is set, through the sized delete when bit 2 is set.
// 0x0000000140CCBC60
void* sub_0000000140CCBC60(Object_140CCBC60* pObject, unsigned int nFlags)
{
    pObject->~Object_140CCBC60();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_14018B6C0*)((char*)&g_0000000141A87F18))->Free(pObject);
        else
            sub_000000014005F410(pObject, 0x908);
    }
    return pObject;
}
