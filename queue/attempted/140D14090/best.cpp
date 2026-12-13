// Scalar deleting destructor: puts back its own vtable, runs the base destructor, then frees the object when asked,
// through the game heap, or with the sized delete when flag 4 is set.
struct Heap_140D14090
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
extern const char g_000000014179C890[];   // 0x000000014179C890
void sub_00000001406736F0(void* pObject);   // 0x00000001406736F0
void sub_000000014005F410(void* pMemory, unsigned long long nSize);   // 0x000000014005F410
// iblis: differs called as the sized delete with the object and its size; the folded empty body ignores both

// 0x0000000140D14090
char* sub_0000000140D14090(char* pThis, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(pThis) = g_000000014179C890;
    sub_00000001406736F0(pThis);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            reinterpret_cast<Heap_140D14090*>(g_0000000141A87F18)->Free(pThis);
        else
            sub_000000014005F410(pThis, 0x558);
    }
    return pThis;
}
