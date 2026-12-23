typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlignment, int nFlags);

extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268

void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlignment, int nFlags);   // 0x00000001407E2F70
void* Object_140F7E980(void* pMemory);   // 0x0000000140F7E980
// iblis: differs the forwarding unit that calls it declared int(void*); as a constructor it returns the object it built, which this caller returns

// 0x0000000140F7D810
void* sub_0000000140F7D810()
{
    void* pMemory = g_0000000141DE7268 ? g_0000000141DE7268(0x2b8, 8, 0) : sub_00000001407E2F70(0x2b8, 8, 0);
    if (pMemory)
    {
        return Object_140F7E980(pMemory);
    }
    return nullptr;
}
