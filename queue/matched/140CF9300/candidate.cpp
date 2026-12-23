struct IAllocator141A87F18 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
void sub_000000014005F410(void* pMemory, unsigned long long nSize);   // 0x000000014005F410
// iblis: differs this caller passes the block and its size (sized delete)
struct Object_1406579A0;
void sub_00000001406579A0(Object_1406579A0* pObject);   // 0x00000001406579A0

// Scalar deleting destructor: free the buffer at +0xE8, destroy the base, then free (bit 0) through the sized delete (bit 2) or the UI allocator.
// 0x0000000140CF9300
char* sub_0000000140CF9300(char* pThis, unsigned int nFlags)
{
    void* pBuffer = *(void**)(pThis + 0xE8);
    if (pBuffer)
        ((IAllocator141A87F18*)((char*)&g_0000000141A87F18))->Free(pBuffer);
    sub_00000001406579A0((Object_1406579A0*)pThis);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
        {
            ((IAllocator141A87F18*)((char*)&g_0000000141A87F18))->Free(pThis);
        }
        else
        {
            sub_000000014005F410(pThis, 0x118);
        }
    }
    return pThis;
}
