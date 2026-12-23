// Scalar deleting destructor: destroys the object, then frees it when asked (sized when flag 4 is set).

class Heap_1401C8C30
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

struct Owner_1401C8C90;
void sub_00000001401C8B20(Owner_1401C8C90* pObject);   // 0x00000001401C8B20
void sub_000000014005F410(void* pMemory, unsigned long long nSize);   // 0x000000014005F410
// iblis: differs the stub definition takes no parameters; this caller passes the object and its size

// 0x00000001401C8C30
void* sub_00000001401C8C30(void* pObject, unsigned int nFlags)
{
    sub_00000001401C8B20((Owner_1401C8C90*)pObject);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_1401C8C30*)((char*)&g_0000000141A87F18))->Free(pObject);
        else
            sub_000000014005F410(pObject, 0xA88);
    }
    return pObject;
}
