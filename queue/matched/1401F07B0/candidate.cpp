struct IAllocator141A87F18 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
void sub_000000014005F410(void* pMemory, unsigned long long nSize);   // 0x000000014005F410
// iblis: differs this caller passes the block and its size (sized delete)
struct Widget_14066E3D0
{
    ~Widget_14066E3D0();   // 0x000000014066E3D0
};
struct Panel_1401F0F40;
void sub_00000001401F0F40(Panel_1401F0F40* pThis);   // 0x00000001401F0F40
extern const char g_00000001417211F0[];   // 0x00000001417211F0

// Scalar deleting destructor: restores the vtable, releases the selected child when it is active and shown,
// runs the base destructor, then frees (bit 0) through the sized delete (bit 2) or the UI allocator.
// 0x00000001401F07B0
char* sub_00000001401F07B0(char* pThis, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(pThis) = g_00000001417211F0;
    char* pSelected = *reinterpret_cast<char**>(pThis + 0x168);
    if (pSelected && pSelected[0x51] && pSelected[0x50])
        sub_00000001401F0F40((Panel_1401F0F40*)pThis);
    ((Widget_14066E3D0*)pThis)->~Widget_14066E3D0();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
        {
            ((IAllocator141A87F18*)((char*)&g_0000000141A87F18))->Free(pThis);
        }
        else
        {
            sub_000000014005F410(pThis, 0x1E0);
        }
    }
    return pThis;
}
