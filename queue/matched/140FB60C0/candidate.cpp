typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlignment, int nFlags);

extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268

void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlignment, int nFlags);   // 0x00000001407E2F70
void* Object_140FB6330(void* pMemory);   // 0x0000000140FB6330
// iblis: differs the forwarding unit that calls it declared int(void*); as a constructor it returns the object it built, which this caller returns
// iblis: differs the forwarding unit that calls it declared int(void*); as a constructor it returns the object it built, which this caller returns

// 0x0000000140FB60C0
void* sub_0000000140FB60C0()
{
    void* pMemory = g_0000000141DE7268 ? g_0000000141DE7268(0x60, 8, 0) : sub_00000001407E2F70(0x60, 8, 0);
    if (pMemory)
    {
        return Object_140FB6330(pMemory);
    }
    return nullptr;
}
