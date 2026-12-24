class IAllocator_415AEB00
{
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

typedef void (*FreeHook_1406FD790)(void* pMemory);
extern FreeHook_1406FD790 g_0000000141E09438;   // 0x0000000141E09438

extern const char g_000000014164FBB0[];   // 0x000000014164FBB0
extern const char g_000000014164FC50[];   // 0x000000014164FC50

struct Object_00000001405D8BF0
{
    const void* pVtbl;
    void* pData;
};
void sub_00000001405D8FA0(Object_00000001405D8BF0* pObject);   // 0x00000001405D8FA0
// iblis: differs the body passes this in rcx; the tree's starter declared no parameters

// Destructor: runs the cleanup, frees the buffer, then drops to the base vtable.
// 0x00000001405D8BF0
void sub_00000001405D8BF0(Object_00000001405D8BF0* pObject)
{
    pObject->pVtbl = g_000000014164FBB0;
    sub_00000001405D8FA0(pObject);
    void* pData = pObject->pData;
    if (g_0000000141E09438)
        g_0000000141E09438(pData);
    else
        sub_0000000140B3AC60()->Free(pData);
    pObject->pVtbl = g_000000014164FC50;
}
