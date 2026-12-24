// Scalar deleting destructor: destroys a string, an optional block of texts, the base widget, then frees the 0x4D0-byte
// object when asked.
struct Heap_14049D2B0
{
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

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Widget_1405FEA90
{
    char aData[0x168];
    ~Widget_1405FEA90();   // 0x00000001405FEA90
};

struct sub_000000014005CC00
{
    char aPad[0x28];
    ~sub_000000014005CC00();   // 0x000000014005CC00
};

struct String_14049D2B0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10 (negative: buffer not owned)
    char aBuffer[0x10];                     // 0x18

    ~String_14049D2B0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Flag_14049D2B0
{
    int n00;
    bool bSet;                              // 0x04
    ~Flag_14049D2B0() { bSet = false; }
};

struct Object_14049D2B0 : Widget_1405FEA90
{
    sub_000000014005CC00 aItems[9];         // 0x168
    Flag_14049D2B0 tFlag2D0;                // 0x2D0
    String_14049D2B0 tText2D8;              // 0x2D8
    char pad300[8];
    String_14049D2B0 tText308;              // 0x308
    String_14049D2B0 tText330;              // 0x330
    char pad358[8];
    String_14049D2B0 tText360;              // 0x360
    char pad388[0x4A0 - 0x388];
    String_14049D2B0 tText4A8;              // 0x4A8
};

// 0x000000014049D2B0
void* sub_000000014049D2B0(Object_14049D2B0* pObject, unsigned int nFlags)
{
    pObject->~Object_14049D2B0();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_14049D2B0*)((char*)&g_0000000141998D18))->Free(pObject);
        else
            sub_0000000140063C80(pObject, 0x4C8);
    }
    return pObject;
}
