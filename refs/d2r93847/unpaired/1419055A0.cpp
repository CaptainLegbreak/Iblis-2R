// Returns the instance at 0x143BF9470, creating it first (0x1419055D0) when there is none yet.

void sub_00000001419055D0();   // 0x00000001419055D0
extern void* g_0000000143BF9470;   // 0x0000000143BF9470

// 0x00000001419055A0
void* sub_00000001419055A0()
{
    if (!g_0000000143BF9470)
    {
        sub_00000001419055D0();
    }

    return g_0000000143BF9470;
}
