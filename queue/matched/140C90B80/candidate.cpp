struct IAllocator141998D18 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
void sub_0000000140063C80(void* pMemory, unsigned long long nSize);   // 0x0000000140063C80
// iblis: differs this caller passes the block and its size (sized delete)
struct sub_0000000140186690_Obj;
void Elem_1405FF260(sub_0000000140186690_Obj* pThis);   // 0x0000000140186690

// Scalar deleting destructor: destroy, then free (bit 0) through the sized delete (bit 2) or the UI allocator.
// 0x0000000140C90B80
char* sub_0000000140C90B80(char* pThis, unsigned int nFlags)
{
    Elem_1405FF260((sub_0000000140186690_Obj*)pThis);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
        {
            ((IAllocator141998D18*)((char*)&g_0000000141998D18))->Free(pThis);
        }
        else
        {
            sub_0000000140063C80(pThis, 0x238);
        }
    }
    return pThis;
}
