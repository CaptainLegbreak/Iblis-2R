// Returns the instance at 0x143BFB470, creating it first (0x141B37C80) when there is none yet.

void sub_0000000141B37C80();   // 0x0000000141B37C80
extern void* g_0000000143BFB470;   // 0x0000000143BFB470

// 0x0000000141B37700
void* sub_0000000141B37700()
{
    if (!g_0000000143BFB470)
    {
        sub_0000000141B37C80();
    }

    return g_0000000143BFB470;
}
