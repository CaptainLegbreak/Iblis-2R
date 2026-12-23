// Scalar deleting destructor: sets the vtable, runs the base destructor, then frees the object when asked (sized when flag 4 is set).

class Heap_1406BCD60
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
extern void* g_0000000141745870[];   // 0x0000000141745870

struct Object_0000000140666FD0;
struct Object_0000000140666FD0
{
    ~Object_0000000140666FD0();   // 0x0000000140666FD0
};
void sub_000000014005F410(void* pMemory, unsigned long long nSize);   // 0x000000014005F410
// iblis: differs the stub definition takes no parameters; this caller passes the object and its size

// 0x00000001406BCD60
void* sub_00000001406BCD60(void* pObject, unsigned int nFlags)
{
    *(void***)pObject = g_0000000141745870;
    ((Object_0000000140666FD0*)pObject)->~Object_0000000140666FD0();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_1406BCD60*)((char*)&g_0000000141A87F18))->Free(pObject);
        else
            sub_000000014005F410(pObject, 0xA8);
    }
    return pObject;
}
