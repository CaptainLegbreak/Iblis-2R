struct IAllocator141998D18 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
void sub_0000000140063C80(void* pMemory, unsigned long long nSize);   // 0x0000000140063C80
// iblis: differs this caller passes the block and its size (sized delete)
struct Widget_1405FEA90
{
    ~Widget_1405FEA90();   // 0x00000001405FEA90
};
void sub_00000001401AC6E0(char* pMember);   // 0x00000001401AC6E0

// Scalar deleting destructor: destroy the member at +0x1B0, free the buffer at +0x180, run the base
// destructor, then free (bit 0) through the sized delete (bit 2) or the UI allocator.
// 0x00000001401AB260
char* sub_00000001401AB260(char* pThis, unsigned int nFlags)
{
    sub_00000001401AC6E0(pThis + 0x1B0);
    void* pBuffer = *(void**)(pThis + 0x180);
    if (pBuffer)
        ((IAllocator141998D18*)((char*)&g_0000000141998D18))->Free(pBuffer);
    ((Widget_1405FEA90*)pThis)->~Widget_1405FEA90();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
        {
            ((IAllocator141998D18*)((char*)&g_0000000141998D18))->Free(pThis);
        }
        else
        {
            sub_0000000140063C80(pThis, 0x1D0);
        }
    }
    return pThis;
}
