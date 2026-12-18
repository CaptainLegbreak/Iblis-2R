// Returns the instance at 0x143BFB008, creating it first (0x141AC7420) when there is none yet.

void sub_0000000141AC7420();   // 0x0000000141AC7420
extern void* g_0000000143BFB008;   // 0x0000000143BFB008

// 0x0000000141AC73F0
void* sub_0000000141AC73F0()
{
    if (!g_0000000143BFB008)
    {
        sub_0000000141AC7420();
    }

    return g_0000000143BFB008;
}
