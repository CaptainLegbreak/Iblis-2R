void sub_0000000140063C80(void*, int);   // 0x0000000140063C80
// iblis: differs the other declaration takes no parameters; this call passes its arguments in registers
struct IAllocator_0000000141527E90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Base_140605B70
{
    char ab000[0x1B8];
    ~Base_140605B70();   // 0x0000000140605B70
};

struct Element_1404979F0
{
    char ab00[0xB8];
    ~Element_1404979F0();   // 0x00000001404979F0
};

// Five rows of ten 0xB8-byte elements on top of the base.
struct Object_140497830 : Base_140605B70
{
    Element_1404979F0 aFirst[10];           // 0x01B8
    Element_1404979F0 aSecond[10];          // 0x08E8
    Element_1404979F0 aThird[10];           // 0x1018
    Element_1404979F0 aFourth[10];          // 0x1748
    Element_1404979F0 aFifth[10];           // 0x1E78
};

// Deleting destructor: destroys the object, then frees it if asked.
// 0x0000000140497830
Object_140497830* sub_0000000140497830(Object_140497830* pThis, unsigned int nFlags)
{
    pThis->~Object_140497830();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            (&g_0000000141998D18)->Free(pThis);
        else
            sub_0000000140063C80(pThis, 0x25B8);
    }
    return pThis;
}
