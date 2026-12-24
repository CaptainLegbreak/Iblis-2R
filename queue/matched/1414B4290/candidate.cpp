typedef void (*PFNFree_1414B23B0)(void* p);
extern PFNFree_1414B23B0 g_0000000141C761F0;   // 0x0000000141C761F0
void sub_00000001414E8158(void* p);   // 0x00000001414E8158
// iblis: differs it frees the block passed in rcx (operator delete), which the units declaring it void() leave out

// 0x00000001414B4290
void sub_00000001414B4290(void* p1, void* p)
{
    if (!p)
        return;
    if (g_0000000141C761F0)
        g_0000000141C761F0(p);
    else
        sub_00000001414E8158(p);
}
