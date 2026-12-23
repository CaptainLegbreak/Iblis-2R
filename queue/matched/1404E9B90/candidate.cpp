// Scalar deleting destructor: destroys a string, an optional block of texts, the base widget, then frees the 0x4D0-byte
// object when asked.
struct Heap_1404E9B90
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* pMemory);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

void sub_000000014005F410(void* pMemory, unsigned long long nSize);   // 0x000000014005F410
// iblis: differs the stub definition takes no parameters; this caller passes the object and its size

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Widget_14066E3D0
{
    char aData[0x168];
    ~Widget_14066E3D0();   // 0x000000014066E3D0
};

struct sub_000000014005CBF0
{
    char aPad[0x28];
    ~sub_000000014005CBF0();   // 0x000000014005CBF0
};

struct String_1404E9B90
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10 (negative: buffer not owned)
    char aBuffer[0x10];                     // 0x18

    ~String_1404E9B90()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Flag_1404E9B90
{
    int n00;
    bool bSet;                              // 0x04
    ~Flag_1404E9B90() { bSet = false; }
};

struct Object_1404E9B90 : Widget_14066E3D0
{
    sub_000000014005CBF0 aItems[9];         // 0x168
    Flag_1404E9B90 tFlag2D0;                // 0x2D0
    String_1404E9B90 tText2D8;              // 0x2D8
    char pad300[8];
    String_1404E9B90 tText308;              // 0x308
    String_1404E9B90 tText330;              // 0x330
    char pad358[8];
    String_1404E9B90 tText360;              // 0x360
    char pad388[0x4A8 - 0x388];
    String_1404E9B90 tText4A8;              // 0x4A8
};

// 0x00000001404E9B90
void* sub_00000001404E9B90(Object_1404E9B90* pObject, unsigned int nFlags)
{
    pObject->~Object_1404E9B90();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_1404E9B90*)((char*)&g_0000000141A87F18))->Free(pObject);
        else
            sub_000000014005F410(pObject, 0x4D0);
    }
    return pObject;
}
