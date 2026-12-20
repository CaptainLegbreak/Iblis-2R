struct IAllocator141A87F18 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
void sub_000000014005F410(void* pMemory, unsigned long long nSize);   // 0x000000014005F410
// iblis: differs this caller passes the block and its size (sized delete)
void sub_0000000140657E90(void* pObject);   // 0x0000000140657E90

// Scalar deleting destructor: destroy, then free (bit 0) through the sized delete (bit 2) or the UI allocator.
// 0x0000000140D0F5F0
char* sub_0000000140D0F5F0(char* pThis, unsigned int nFlags)
{
    sub_0000000140657E90(pThis);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
        {
            ((IAllocator141A87F18*)g_0000000141A87F18)->Free(pThis);
        }
        else
        {
            sub_000000014005F410(pThis, 0x218);
        }
    }
    return pThis;
}
