struct IAllocator141998D18 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
void sub_0000000140063C80(void* pMemory, unsigned long long nSize);   // 0x0000000140063C80
// iblis: differs this caller passes the block and its size (sized delete)
void sub_0000000140605B70(char* pThis);   // 0x0000000140605B70

// Scalar deleting destructor: free the buffer at +0x1B8, destroy the base, then free (bit 0) through the sized delete (bit 2) or the UI allocator.
// 0x00000001406471D0
char* sub_00000001406471D0(char* pThis, unsigned int nFlags)
{
    void* pBuffer = *(void**)(pThis + 0x1B8);
    if (pBuffer)
        ((IAllocator141998D18*)((char*)&g_0000000141998D18))->Free(pBuffer);
    sub_0000000140605B70(pThis);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
        {
            ((IAllocator141998D18*)((char*)&g_0000000141998D18))->Free(pThis);
        }
        else
        {
            sub_0000000140063C80(pThis, 0x210);
        }
    }
    return pThis;
}
