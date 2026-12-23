class Heap_1404D9FA0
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
void sub_000000014005F410(void* pMemory, int nSize);   // 0x000000014005F410
// iblis: differs the definition is recovered as void(); the sized delete takes the memory and its size
void sub_00000001404DA000(char* pThis);   // 0x00000001404DA000

// Scalar deleting destructor (compiler-made in the original): destroys, then frees when bit 0 of the flags is set,
// through the sized delete when bit 2 is set and the heap otherwise.
// 0x00000001404D9FA0
void* sub_00000001404D9FA0(char* pObject, unsigned int nFlags)
{
    sub_00000001404DA000(pObject);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_1404D9FA0*)((char*)&g_0000000141A87F18))->Free(pObject);
        else
            sub_000000014005F410(pObject, 0x1718);
    }
    return pObject;
}
