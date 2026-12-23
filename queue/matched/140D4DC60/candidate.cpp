// Scalar deleting destructor: destroys the object, then frees it when bit 0 is set, through the sized delete when
// bit 2 is also set and through the global heap otherwise.
class Heap
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void free(void* p);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
void sub_000000014005F410(void* pMemory, unsigned long long nSize);   // 0x000000014005F410
// iblis: differs the sized delete takes the block and its size; this caller passes both
struct Widget_14066E3D0
{
    ~Widget_14066E3D0();   // 0x000000014066E3D0
};

// 0x0000000140D4DC60
char* sub_0000000140D4DC60(char* pThis, unsigned int nFlags)
{
    ((Widget_14066E3D0*)pThis)->~Widget_14066E3D0();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap*)((char*)&g_0000000141A87F18))->free(pThis);
        else
            sub_000000014005F410(pThis, 0x268);
    }
    return pThis;
}
