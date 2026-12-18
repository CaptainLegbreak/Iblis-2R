// Returns the instance at 0x143BFB000, creating it first (0x141AC7420) when there is none yet.

void sub_0000000141AC7420();   // 0x0000000141AC7420
extern void* g_0000000143BFB000;   // 0x0000000143BFB000

// 0x0000000141AC73C0
void* sub_0000000141AC73C0()
{
    if (!g_0000000143BFB000)
    {
        sub_0000000141AC7420();
    }

    return g_0000000143BFB000;
}
