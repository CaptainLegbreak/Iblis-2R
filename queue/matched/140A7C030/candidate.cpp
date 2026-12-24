struct Instance_140A7C030 { virtual void Delete(int nFlags); };
extern Instance_140A7C030* g_0000000141E37040;   // 0x0000000141E37040
extern int g_0000000141E37038;   // 0x0000000141E37038
// 0x0000000140A7C030
bool sub_0000000140A7C030()
{
    if (g_0000000141E37040)
    {
        g_0000000141E37040->Delete(1);
        g_0000000141E37040 = nullptr;
    }
    g_0000000141E37038 = 0;
    return true;
}
