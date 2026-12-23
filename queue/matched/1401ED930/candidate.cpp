struct IAllocator141A87F18 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
void sub_000000014005F410(void* pMemory, unsigned long long nSize);   // 0x000000014005F410
// iblis: differs this caller passes the block and its size (sized delete)
struct Widget_14066E3D0
{
    ~Widget_14066E3D0();   // 0x000000014066E3D0
};
void sub_00000001401EEDB0(char* pMember);   // 0x00000001401EEDB0

// Scalar deleting destructor: destroy the member at +0x1B0, free the buffer at +0x180, run the base
// destructor, then free (bit 0) through the sized delete (bit 2) or the UI allocator.
// 0x00000001401ED930
char* sub_00000001401ED930(char* pThis, unsigned int nFlags)
{
    sub_00000001401EEDB0(pThis + 0x1B0);
    void* pBuffer = *(void**)(pThis + 0x180);
    if (pBuffer)
        ((IAllocator141A87F18*)((char*)&g_0000000141A87F18))->Free(pBuffer);
    ((Widget_14066E3D0*)pThis)->~Widget_14066E3D0();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
        {
            ((IAllocator141A87F18*)((char*)&g_0000000141A87F18))->Free(pThis);
        }
        else
        {
            sub_000000014005F410(pThis, 0x1D0);
        }
    }
    return pThis;
}
