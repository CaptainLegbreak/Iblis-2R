extern char g_00000001420684B0[];   // 0x00000001420684B0
extern char g_00000001420684D0[];   // 0x00000001420684D0
void Clear(void* pObject);   // 0x0000000140069EC0
void sub_000000014006A120(void* pObject);   // 0x000000014006A120

// Destroys two static objects at exit.
// 0x00000001415B9DB0
void sub_00000001415B9DB0()
{
    Clear(g_00000001420684B0);
    sub_000000014006A120(g_00000001420684D0);
}
