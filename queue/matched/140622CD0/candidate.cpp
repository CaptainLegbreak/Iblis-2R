// Scalar deleting destructor: destroys the object, then frees it when asked, through the game heap, or with the sized
// delete when flag 4 is set.
struct Heap_140622E60
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
struct Object_140622D30;
void sub_0000000140622D30(Object_140622D30* pThis);   // 0x0000000140622D30
void sub_0000000140063C80(void* pMemory, unsigned long long nSize);   // 0x0000000140063C80
// iblis: differs called as the sized delete with the object and its size; the folded empty body ignores both

// 0x0000000140622CD0
char* sub_0000000140622CD0(char* pThis, unsigned int nFlags)
{
    sub_0000000140622D30((Object_140622D30*)pThis);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            reinterpret_cast<Heap_140622E60*>((char*)&g_0000000141998D18)->Free(pThis);
        else
            sub_0000000140063C80(pThis, 0x208);
    }
    return pThis;
}
