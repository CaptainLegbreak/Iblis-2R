class Heap_140CA8440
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

struct String_140CA8440
{
    char* pData;
    unsigned long long nSize;
    long long nCapacity;                    // negative: the text is in aBuffer
    char aBuffer[16];

    void Destroy()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct sub_000000014005CBF0_Handle;
void sub_000000014005CBF0(sub_000000014005CBF0_Handle* pThis);   // 0x000000014005CBF0
struct Map_140069240;
void sub_0000000140069240(Map_140069240* pMap);   // 0x0000000140069240
struct Array_140CA9F90;
void sub_0000000140CA9F90(Array_140CA9F90* pArray);   // 0x0000000140CA9F90

struct Object_140CA8440
{
    char aBase[0x188];                      // 0x000
    char aArray[0x1B8 - 0x188];             // 0x188
    char aHandles[10][0x28];                // 0x1B8
    char aMap[0x368 - 0x348];               // 0x348
    String_140CA8440 sFirst;                // 0x368
    char _unk0x390[0x3B8 - 0x390];
    String_140CA8440 sSecond;               // 0x3B8
    char _unk0x3E0[0x408 - 0x3E0];
    String_140CA8440 sThird;                // 0x408
    char _unk0x430[0x458 - 0x430];
};

// Scalar deleting destructor (compiler-made in the original): frees the three strings, destroys the map, the ten
// handles (last first) and the array, runs the base destructor, then frees when bit 0 of the flags is set, through
// the sized delete when bit 2 is set and the heap otherwise.
// 0x0000000140CA8440
void* sub_0000000140CA8440(Object_140CA8440* pObject, unsigned int nFlags)
{
    pObject->sThird.Destroy();
    pObject->sSecond.Destroy();
    pObject->sFirst.Destroy();
    sub_0000000140069240((Map_140069240*)pObject->aMap);
    char (*pHandle)[0x28] = pObject->aHandles + 10;
    for (unsigned long long n = 10; n; --n)
    {
        --pHandle;
        sub_000000014005CBF0((sub_000000014005CBF0_Handle*)*pHandle);
    }
    sub_0000000140CA9F90((Array_140CA9F90*)pObject->aArray);
    sub_000000014066E3D0(pObject);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_140CA8440*)((char*)&g_0000000141A87F18))->Free(pObject);
        else
            sub_000000014005F410(pObject, 0x458);
    }
    return pObject;
}
