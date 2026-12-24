struct Instance_140A59F30 { virtual void Delete(int nFlags); };
extern Instance_140A59F30* g_0000000141E36B90;   // 0x0000000141E36B90
extern int g_0000000141E36B88;   // 0x0000000141E36B88
// 0x0000000140A59F30
bool sub_0000000140A59F30()
{
    if (g_0000000141E36B90)
    {
        g_0000000141E36B90->Delete(1);
        g_0000000141E36B90 = nullptr;
    }
    g_0000000141E36B88 = 0;
    return true;
}
