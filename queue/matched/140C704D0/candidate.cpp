// Scalar deleting destructor: destroys the 15-element member array, the owned object at 0x168 and the base, then frees the object when asked.

class Heap_140C704D0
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
    char aData[0x168];
    ~Widget_1405FEA90();   // 0x00000001405FEA90
};

struct sub_000000014005CC00
{
    char aPad[0x28];
    ~sub_000000014005CC00();   // 0x000000014005CC00
};

struct Object_140C721E0;
void sub_0000000140C721E0(void* pUnused, Object_140C721E0* pObject);   // 0x0000000140C721E0

struct Owned_140C704D0
{
    Object_140C721E0* pObject;              // 0x00
    ~Owned_140C704D0()
    {
        if (pObject)
            sub_0000000140C721E0(nullptr, pObject);
    }
};

struct Obj_140C704D0 : Widget_1405FEA90
{
    Owned_140C704D0 tOwned;                 // 0x168
    char unk0x170[8];
    sub_000000014005CC00 aItems[15];        // 0x178
    char aTail[0x30];
};

// 0x0000000140C704D0
void* sub_0000000140C704D0(Obj_140C704D0* pObject, unsigned int nFlags)
{
    pObject->~Obj_140C704D0();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_140C704D0*)((char*)&g_0000000141998D18))->Free(pObject);
        else
            sub_0000000140063C80(pObject, 0x400);
    }
    return pObject;
}
