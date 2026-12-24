typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlignment, int nFlags);

extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060

void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlignment, int nFlags);   // 0x0000000140771E50
void* Object_140EF2400(void* pMemory);   // 0x0000000140EF2400
// iblis: differs the forwarding unit that calls it declared int(void*); as a constructor it returns the object it built, which this caller returns

// 0x0000000140EEFE30
void* sub_0000000140EEFE30()
{
    void* pMemory = g_0000000141CF8060 ? g_0000000141CF8060(0x168, 8, 0) : sub_0000000140771E50(0x168, 8, 0);
    if (pMemory)
    {
        return Object_140EF2400(pMemory);
    }
    return nullptr;
}
