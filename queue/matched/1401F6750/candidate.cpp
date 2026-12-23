// Scalar deleting destructor: sets the vtable, runs the base destructor, then frees the object when asked (sized when flag 4 is set).

class Heap_1401F6750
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
extern void* g_0000000141721958[];   // 0x0000000141721958

struct Object_1401DACA0;
void sub_00000001401DACA0(Object_1401DACA0* pThis);   // 0x00000001401DACA0
void sub_000000014005F410(void* pMemory, unsigned long long nSize);   // 0x000000014005F410
// iblis: differs the stub definition takes no parameters; this caller passes the object and its size

// 0x00000001401F6750
void* sub_00000001401F6750(void* pObject, unsigned int nFlags)
{
    *(void***)pObject = g_0000000141721958;
    sub_00000001401DACA0((Object_1401DACA0*)pObject);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_1401F6750*)((char*)&g_0000000141A87F18))->Free(pObject);
        else
            sub_000000014005F410(pObject, 0x5D8);
    }
    return pObject;
}
