// Scalar deleting destructor: destroys the object, then frees it when asked (sized when flag 4 is set).

class Heap_1401F22A0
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

void sub_00000001401C89E0(void* pObject);   // 0x00000001401C89E0
void sub_000000014005F410(void* pMemory, unsigned long long nSize);   // 0x000000014005F410
// iblis: differs the stub definition takes no parameters; this caller passes the object and its size

// 0x00000001401F22A0
void* sub_00000001401F22A0(void* pObject, unsigned int nFlags)
{
    sub_00000001401C89E0(pObject);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_1401F22A0*)((char*)&g_0000000141A87F18))->Free(pObject);
        else
            sub_000000014005F410(pObject, 0x158);
    }
    return pObject;
}
