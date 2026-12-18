// Returns the instance at 0x143BF8980, creating it first (0x1418BEAE0) when there is none yet.

void sub_00000001418BEAE0();   // 0x00000001418BEAE0
extern void* g_0000000143BF8980;   // 0x0000000143BF8980

// 0x00000001418BEAB0
void* sub_00000001418BEAB0()
{
    if (!g_0000000143BF8980)
    {
        sub_00000001418BEAE0();
    }

    return g_0000000143BF8980;
}
