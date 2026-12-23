// Scalar deleting destructor: destroys the object, then frees it when asked (sized when flag 4 is set).

class Heap_140657A00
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

struct Object_1406579A0;
void sub_00000001406579A0(Object_1406579A0* pObject);   // 0x00000001406579A0
void sub_000000014005F410(void* pMemory, unsigned long long nSize);   // 0x000000014005F410
// iblis: differs the stub definition takes no parameters; this caller passes the object and its size

// 0x0000000140657A00
void* sub_0000000140657A00(void* pObject, unsigned int nFlags)
{
    sub_00000001406579A0((Object_1406579A0*)pObject);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_140657A00*)((char*)&g_0000000141A87F18))->Free(pObject);
        else
            sub_000000014005F410(pObject, 0xD0);
    }
    return pObject;
}
