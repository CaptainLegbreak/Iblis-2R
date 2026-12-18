// Returns the instance at 0x1435E0C40, creating it first (0x141367950) when there is none yet.

void sub_0000000141367950();   // 0x0000000141367950
extern void* g_00000001435E0C40;   // 0x00000001435E0C40

// 0x0000000141367920
void* sub_0000000141367920()
{
    if (!g_00000001435E0C40)
    {
        sub_0000000141367950();
    }

    return g_00000001435E0C40;
}
