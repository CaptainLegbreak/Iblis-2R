// Scalar deleting destructor: destroys the 15-element member array, the owned object at 0x168 and the base, then frees the object when asked.

class Heap_140CF1010
{
public:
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

struct Object_140CF2B40;
void sub_0000000140CF2B40(void* pUnused, Object_140CF2B40* pObject);   // 0x0000000140CF2B40

struct Owned_140CF1010
{
    Object_140CF2B40* pObject;              // 0x00
    ~Owned_140CF1010()
    {
        if (pObject)
            sub_0000000140CF2B40(nullptr, pObject);
    }
};

struct Obj_140CF1010 : Widget_14066E3D0
{
    Owned_140CF1010 tOwned;                 // 0x168
    char unk0x170[8];
    sub_000000014005CBF0 aItems[15];        // 0x178
    char aTail[0x30];
};

// 0x0000000140CF1010
void* sub_0000000140CF1010(Obj_140CF1010* pObject, unsigned int nFlags)
{
    pObject->~Obj_140CF1010();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_140CF1010*)((char*)&g_0000000141A87F18))->Free(pObject);
        else
            sub_000000014005F410(pObject, 0x400);
    }
    return pObject;
}
