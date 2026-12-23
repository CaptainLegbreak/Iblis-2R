// Scalar deleting destructor: sets the vtable, runs the base destructor, then frees the object when asked (sized when flag 4 is set).

class Heap_1401F2360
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
extern void* g_00000001417214C8[];   // 0x00000001417214C8

void sub_00000001401C89E0(void* pObject);   // 0x00000001401C89E0
void sub_000000014005F410(void* pMemory, unsigned long long nSize);   // 0x000000014005F410
// iblis: differs the stub definition takes no parameters; this caller passes the object and its size

// 0x00000001401F2360
void* sub_00000001401F2360(void* pObject, unsigned int nFlags)
{
    *(void***)pObject = g_00000001417214C8;
    sub_00000001401C89E0(pObject);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_1401F2360*)((char*)&g_0000000141A87F18))->Free(pObject);
        else
            sub_000000014005F410(pObject, 0x1A8);
    }
    return pObject;
}
