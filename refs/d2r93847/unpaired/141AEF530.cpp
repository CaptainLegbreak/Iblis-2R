// Returns the instance at 0x143BFB318, creating it first (0x141AEF5C0) when there is none yet.

void sub_0000000141AEF5C0();   // 0x0000000141AEF5C0
extern void* g_0000000143BFB318;   // 0x0000000143BFB318

// 0x0000000141AEF530
void* sub_0000000141AEF530()
{
    if (!g_0000000143BFB318)
    {
        sub_0000000141AEF5C0();
    }

    return g_0000000143BFB318;
}
