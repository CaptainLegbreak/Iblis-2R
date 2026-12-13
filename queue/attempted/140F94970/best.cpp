typedef void* (*AllocFunc)(unsigned long long nSize, unsigned long long nAlignment, unsigned long long nFlags);

extern AllocFunc g_0000000141DE7268;   // 0x0000000141DE7268

void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlignment, unsigned long long nFlags);   // 0x00000001407E2F70
void* sub_0000000140F95260(void* pMemory);   // 0x0000000140F95260

// 0x0000000140F94970
void* sub_0000000140F94970()
{
    void* pMemory = g_0000000141DE7268 ? g_0000000141DE7268(0x58, 8, 0) : sub_00000001407E2F70(0x58, 8, 0);
    if (pMemory)
    {
        return sub_0000000140F95260(pMemory);
    }
    return nullptr;
}
