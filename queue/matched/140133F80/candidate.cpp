struct HWND__;
extern HWND__* g_0000000141E07BB8;   // 0x0000000141E07BB8

struct CursorSet_140B3BFF0;
void sub_0000000140B3BFF0(void* hWnd, CursorSet_140B3BFF0* pArg1, unsigned int pArg2);   // 0x0000000140B3BFF0
struct CursorArray_140B3C930;
void sub_0000000140B3C930(CursorArray_140B3C930* pObject);   // 0x0000000140B3C930

struct Slot_140133F80
{
    void* pObject;                          // 0x00
    char unk0x08[0x18 - 0x08];
};

extern Slot_140133F80 g_00000001418FAD90[10];   // 0x00000001418FAD90
extern void* g_0000000141DEBB40[10];   // 0x0000000141DEBB40

// Releases the window's objects: the ten slot objects and the ten loose ones, clearing each pointer.
// 0x0000000140133F80
void sub_0000000140133F80()
{
    sub_0000000140B3BFF0((void*)g_0000000141E07BB8, (CursorSet_140B3BFF0*)nullptr, (unsigned int)nullptr);
    for (int n = 0; n < (long long)sizeof(g_00000001418FAD90); n += sizeof(Slot_140133F80))
    {
        if ((*(Slot_140133F80*)((char*)g_00000001418FAD90 + n)).pObject)
        {
            sub_0000000140B3C930((CursorArray_140B3C930*)((*(Slot_140133F80*)((char*)g_00000001418FAD90 + n)).pObject));
            (*(Slot_140133F80*)((char*)g_00000001418FAD90 + n)).pObject = nullptr;
        }
    }
    for (int i = 0; i < 10; ++i)
    {
        if (g_0000000141DEBB40[i])
        {
            sub_0000000140B3C930((CursorArray_140B3C930*)g_0000000141DEBB40[i]);
            g_0000000141DEBB40[i] = nullptr;
        }
    }
}
