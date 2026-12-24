struct IAllocator141998D18 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
void sub_0000000140063C80(void* pMemory, unsigned long long nSize);   // 0x0000000140063C80
// iblis: differs this caller passes the block and its size (sized delete)
struct Object_1405E8060;
void sub_00000001405F7690(Object_1405E8060* pObject);   // 0x00000001405F7690
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// Scalar deleting destructor: free the buffer at +0xA8, destroy the base, then free (bit 0) through the sized delete (bit 2) or the UI allocator.
// 0x0000000140CB44C0
char* sub_0000000140CB44C0(char* pThis, unsigned int nFlags)
{
    void* pBuffer = *(void**)(pThis + 0xA8);
    if (pBuffer)
        ((IAllocator141998D18*)((char*)&g_0000000141998D18))->Free(pBuffer);
    sub_00000001405F7690((Object_1405E8060*)pThis);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
        {
            ((IAllocator141998D18*)((char*)&g_0000000141998D18))->Free(pThis);
        }
        else
        {
            sub_0000000140063C80(pThis, 0xC8);
        }
    }
    return pThis;
}
