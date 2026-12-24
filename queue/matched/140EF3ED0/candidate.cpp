typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlignment, int nFlags);

extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060

void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlignment, int nFlags);   // 0x0000000140771E50
void* Object_140EF44B0(void* pMemory);   // 0x0000000140EF44B0
// iblis: differs the forwarding unit that calls it declared int(void*); as a constructor it returns the object it built, which this caller returns

// 0x0000000140EF3ED0
void* sub_0000000140EF3ED0()
{
    void* pMemory = g_0000000141CF8060 ? g_0000000141CF8060(0xb0, 8, 0) : sub_0000000140771E50(0xb0, 8, 0);
    if (pMemory)
    {
        return Object_140EF44B0(pMemory);
    }
    return nullptr;
}
