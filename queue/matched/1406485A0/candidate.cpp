class IAllocator_415AEB00
{
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

typedef void (*sub_00000001407956E0_Free)(void* pMemory);
extern sub_00000001407956E0_Free g_0000000141EF86A0;   // 0x0000000141EF86A0

extern const char g_000000014173C820[];   // 0x000000014173C820
extern const char g_000000014173C8C0[];   // 0x000000014173C8C0

struct Object_00000001406485A0
{
    const void* pVtbl;
    void* pData;
};
void sub_0000000140648950(Object_00000001406485A0* pObject);   // 0x0000000140648950
// iblis: differs the body passes this in rcx; the tree's starter declared no parameters

// Destructor: runs the cleanup, frees the buffer, then drops to the base vtable.
// 0x00000001406485A0
void sub_00000001406485A0(Object_00000001406485A0* pObject)
{
    pObject->pVtbl = g_000000014173C820;
    sub_0000000140648950(pObject);
    void* pData = pObject->pData;
    if (g_0000000141EF86A0)
        g_0000000141EF86A0(pData);
    else
        sub_0000000140BB4BD0()->Free(pData);
    pObject->pVtbl = g_000000014173C8C0;
}
