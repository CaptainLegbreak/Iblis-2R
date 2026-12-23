class Heap_1404E0090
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
struct Screen_1404E1C00
{
    ~Screen_1404E1C00();   // 0x00000001404E1C00
};

// Scalar deleting destructor (compiler-made in the original): destroys, then frees when bit 0 of the flags is set,
// through the sized delete when bit 2 is set and the heap otherwise.
// 0x00000001404E0090
void* sub_00000001404E0090(char* pObject, unsigned int nFlags)
{
    ((Screen_1404E1C00*)pObject)->~Screen_1404E1C00();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_1404E0090*)((char*)&g_0000000141A87F18))->Free(pObject);
        else
            sub_000000014005F410(pObject, 0xEA0);
    }
    return pObject;
}
