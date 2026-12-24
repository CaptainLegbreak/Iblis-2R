class Heap_140C2C930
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

struct String_140C2C930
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
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct sub_000000014005CC00_Handle;
void sub_000000014005CC00(sub_000000014005CC00_Handle* pThis);   // 0x000000014005CC00
struct Map_140063F50;
void sub_0000000140063F50(Map_140063F50* pMap);   // 0x0000000140063F50
struct Array_1400C3D00;
void sub_00000001400C3D00(Array_1400C3D00* pArray);   // 0x00000001400C3D00

struct Object_140C2C930
{
    char aBase[0x180];                      // 0x000
    char aArray[0x1B0 - 0x180];             // 0x180
    char aHandles[10][0x28];                // 0x1B0
    char aMap[0x360 - 0x340];               // 0x340
    String_140C2C930 sFirst;                // 0x360
    char _unk0x390[0x3B0 - 0x388];
    String_140C2C930 sSecond;               // 0x3B0
    char _unk0x3E0[0x400 - 0x3D8];
    String_140C2C930 sThird;                // 0x400
    char _unk0x430[0x448 - 0x428];
};

// Scalar deleting destructor (compiler-made in the original): frees the three strings, destroys the map, the ten
// handles (last first) and the array, runs the base destructor, then frees when bit 0 of the flags is set, through
// the sized delete when bit 2 is set and the heap otherwise.
// 0x0000000140C2C930
void* sub_0000000140C2C930(Object_140C2C930* pObject, unsigned int nFlags)
{
    pObject->sThird.Destroy();
    pObject->sSecond.Destroy();
    pObject->sFirst.Destroy();
    sub_0000000140063F50((Map_140063F50*)pObject->aMap);
    char (*pHandle)[0x28] = pObject->aHandles + 10;
    for (unsigned long long n = 10; n; --n)
    {
        --pHandle;
        sub_000000014005CC00((sub_000000014005CC00_Handle*)*pHandle);
    }
    sub_00000001400C3D00((Array_1400C3D00*)pObject->aArray);
    sub_00000001405FEA90(pObject);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_140C2C930*)((char*)&g_0000000141998D18))->Free(pObject);
        else
            sub_0000000140063C80(pObject, 0x450);
    }
    return pObject;
}
