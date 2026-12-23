// Scalar deleting destructor: destroys the object, then frees it when asked, through the game heap, or with the sized
// delete when flag 4 is set.
struct Heap_1406929F0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
struct sub_000000014067E290_Obj;
void sub_000000014067E290(sub_000000014067E290_Obj* pThis);   // 0x000000014067E290
void sub_000000014005F410(void* pMemory, unsigned long long nSize);   // 0x000000014005F410
// iblis: differs called as the sized delete with the object and its size; the folded empty body ignores both

// 0x0000000140CB4270
char* sub_0000000140CB4270(char* pThis, unsigned int nFlags)
{
    sub_000000014067E290((sub_000000014067E290_Obj*)pThis);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            reinterpret_cast<Heap_1406929F0*>((char*)&g_0000000141A87F18)->Free(pThis);
        else
            sub_000000014005F410(pThis, 0x8c0);
    }
    return pThis;
}
