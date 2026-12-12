struct Instance_140AD3CC0 { virtual void Delete(int nFlags); };
extern Instance_140AD3CC0* g_0000000141F25E00;   // 0x0000000141F25E00
extern int g_0000000141F25DF8;   // 0x0000000141F25DF8
// 0x0000000140AD3CC0
bool sub_0000000140AD3CC0()
{
    if (g_0000000141F25E00)
    {
        g_0000000141F25E00->Delete(1);
        g_0000000141F25E00 = nullptr;
    }
    g_0000000141F25DF8 = 0;
    return true;
}
