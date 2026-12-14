struct HWND__;
extern HWND__* g_0000000141EF6E20;   // 0x0000000141EF6E20

void sub_0000000140BB5EF0(HWND__* hWnd, void* pArg1, void* pArg2);   // 0x0000000140BB5EF0
void sub_0000000140BB6990(void* pObject);   // 0x0000000140BB6990

struct Slot_140160170
{
    void* pObject;                          // 0x00
    char unk0x08[0x18 - 0x08];
};

extern Slot_140160170 g_00000001419E9E00[10];   // 0x00000001419E9E00
extern void* g_0000000141EDADE0[10];   // 0x0000000141EDADE0

// Releases the window's objects: the ten slot objects and the ten loose ones, clearing each pointer.
// 0x0000000140160170
void sub_0000000140160170()
{
    sub_0000000140BB5EF0(g_0000000141EF6E20, nullptr, nullptr);
    for (int i = 0; i < 10; ++i)
    {
        if (g_00000001419E9E00[i].pObject)
        {
            sub_0000000140BB6990(g_00000001419E9E00[i].pObject);
            g_00000001419E9E00[i].pObject = nullptr;
        }
    }
    for (int i = 0; i < 10; ++i)
    {
        if (g_0000000141EDADE0[i])
        {
            sub_0000000140BB6990(g_0000000141EDADE0[i]);
            g_0000000141EDADE0[i] = nullptr;
        }
    }
}
