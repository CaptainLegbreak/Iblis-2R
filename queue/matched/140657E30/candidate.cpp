// Scalar deleting destructor: destroys the object, then frees it when asked (sized when flag 4 is set).

class Heap_140657E30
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


struct Widget_140657E90
{
    ~Widget_140657E90();   // 0x0000000140657E90
};
void sub_000000014005F410(void* pMemory, unsigned long long nSize);   // 0x000000014005F410
// iblis: differs the stub definition takes no parameters; this caller passes the object and its size

// 0x0000000140657E30
void* sub_0000000140657E30(void* pObject, unsigned int nFlags)
{
    ((Widget_140657E90*)((void*)pObject))->~Widget_140657E90();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_140657E30*)((char*)&g_0000000141A87F18))->Free(pObject);
        else
            sub_000000014005F410(pObject, 0x200);
    }
    return pObject;
}
