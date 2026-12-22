extern char g_0000000142067ED0[];   // 0x0000000142067ED0
extern char g_0000000142067EF0[];   // 0x0000000142067EF0
void Clear(void* pObject);   // 0x0000000140069EC0
void sub_000000014006A120(void* pObject);   // 0x000000014006A120

// Destroys two static objects at exit.
// 0x00000001415B9C50
void sub_00000001415B9C50()
{
    Clear(g_0000000142067ED0);
    sub_000000014006A120(g_0000000142067EF0);
}
