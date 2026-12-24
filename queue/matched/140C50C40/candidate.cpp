class Heap_140156FF0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* pMemory);
};
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
void sub_0000000140063C80(void* pMemory, int nSize);   // 0x0000000140063C80
// iblis: differs the definition is recovered as void(); the sized delete takes the memory and its size
void sub_00000001405FEA90(void* pThis);   // 0x00000001405FEA90
// iblis: differs the base Widget_1405FEA90 destructor, called here as a plain function on the object
struct sub_000000014005CC00_Handle;
void sub_000000014005CC00(sub_000000014005CC00_Handle* pThis);   // 0x000000014005CC00

struct String_140C50C40
{
    char aData[0x28];

    ~String_140C50C40() { sub_000000014005CC00((sub_000000014005CC00_Handle*)this); }
};

struct Vector_140C50C40
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative: the storage is not owned

    ~Vector_140C50C40()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

extern void* g_00000001416A9D38[];   // 0x00000001416A9D38

struct Base_140C50C40
{
    void** pVtbl;                           // 0x000
    char aUnk008[0x188];
    ~Base_140C50C40() { sub_00000001405FEA90(this); }
};

struct Object_140C50C40 : Base_140C50C40
{
    String_140C50C40 aFirst[8];             // 0x190
    String_140C50C40 aSecond[8];            // 0x2D0
    String_140C50C40 aThird[8];             // 0x410
    String_140C50C40 aFourth[8];            // 0x550
    String_140C50C40 aFifth[8];             // 0x690
    char aUnk7D0[0x898 - 0x7D0];
    Vector_140C50C40 tItems;                // 0x898
    char aUnk8B0[0x908 - 0x8B0];

    ~Object_140C50C40() { pVtbl = g_00000001416A9D38; }
};

// Scalar deleting destructor (compiler-made in the original): frees the vector and five arrays of eight strings, runs the
// base destructor, then frees when bit 0 of the flags is set, through the sized delete when bit 2 is set.
// 0x0000000140C50C40
void* sub_0000000140C50C40(Object_140C50C40* pObject, unsigned int nFlags)
{
    pObject->~Object_140C50C40();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_140156FF0*)((char*)&g_0000000141998D18))->Free(pObject);
        else
            sub_0000000140063C80(pObject, 0x908);
    }
    return pObject;
}
