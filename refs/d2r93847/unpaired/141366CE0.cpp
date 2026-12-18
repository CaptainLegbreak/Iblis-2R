// Returns the instance at 0x1435E0C00, creating it first (0x141366D10) when there is none yet.

void sub_0000000141366D10();   // 0x0000000141366D10
extern void* g_00000001435E0C00;   // 0x00000001435E0C00

// 0x0000000141366CE0
void* sub_0000000141366CE0()
{
    if (!g_00000001435E0C00)
    {
        sub_0000000141366D10();
    }

    return g_00000001435E0C00;
}
