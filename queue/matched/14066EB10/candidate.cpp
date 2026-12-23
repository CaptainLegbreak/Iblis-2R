// Scalar deleting destructor: destroys the 8-element member array and base, then frees the object when asked.

class Heap_14066EB10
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

struct Base_14066EB10
{
    char aPad[0x680];
    ~Base_14066EB10();   // 0x000000014066EBB0
};

struct Elem_14066EB10
{
    char aPad[0x230];
    ~Elem_14066EB10();   // 0x00000001401C8AB0
};

struct Obj_14066EB10 : Base_14066EB10
{
    Elem_14066EB10 aItems[8];
    char aTail[0x20];
};

// 0x000000014066EB10
void* sub_000000014066EB10(Obj_14066EB10* pObject, unsigned int nFlags)
{
    pObject->~Obj_14066EB10();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_14066EB10*)((char*)&g_0000000141A87F18))->Free(pObject);
        else
            sub_000000014005F410(pObject, 0x1820);
    }
    return pObject;
}
