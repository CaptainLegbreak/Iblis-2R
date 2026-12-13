struct Instance_140AF5DC0 { virtual void Delete(int nFlags); };
extern Instance_140AF5DC0* g_0000000141F262B0;   // 0x0000000141F262B0
extern int g_0000000141F262A8;   // 0x0000000141F262A8
// 0x0000000140AF5DC0
bool sub_0000000140AF5DC0()
{
    if (g_0000000141F262B0)
    {
        g_0000000141F262B0->Delete(1);
        g_0000000141F262B0 = nullptr;
    }
    g_0000000141F262A8 = 0;
    return true;
}
