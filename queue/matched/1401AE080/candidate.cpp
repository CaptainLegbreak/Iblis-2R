struct IAllocator141998D18 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
void sub_0000000140063C80(void* pMemory, unsigned long long nSize);   // 0x0000000140063C80
// iblis: differs this caller passes the block and its size (sized delete)
struct Widget_1405FEA90
{
    ~Widget_1405FEA90();   // 0x00000001405FEA90
};
struct Panel_1401AE810;
void sub_00000001401AE810(Panel_1401AE810* pThis);   // 0x00000001401AE810
extern const char g_0000000141634FA0[];   // 0x0000000141634FA0

// Scalar deleting destructor: restores the vtable, releases the selected child when it is active and shown,
// runs the base destructor, then frees (bit 0) through the sized delete (bit 2) or the UI allocator.
// 0x00000001401AE080
char* sub_00000001401AE080(char* pThis, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(pThis) = g_0000000141634FA0;
    char* pSelected = *reinterpret_cast<char**>(pThis + 0x168);
    if (pSelected && pSelected[0x51] && pSelected[0x50])
        sub_00000001401AE810((Panel_1401AE810*)pThis);
    ((Widget_1405FEA90*)pThis)->~Widget_1405FEA90();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
        {
            ((IAllocator141998D18*)((char*)&g_0000000141998D18))->Free(pThis);
        }
        else
        {
            sub_0000000140063C80(pThis, 0x1E0);
        }
    }
    return pThis;
}
