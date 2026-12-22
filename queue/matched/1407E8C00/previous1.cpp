typedef void* (*sub_00000001407E8C00_AllocFn)(unsigned long long nSize, unsigned long long nAlign, void* pContext);
extern sub_00000001407E8C00_AllocFn g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, void* pContext);   // 0x00000001407E2F70
void* sub_00000001407E9180(void* pObject);   // 0x00000001407E9180

// 0x00000001407E8C00
void* sub_00000001407E8C00()
{
    void* pMemory = g_0000000141DE7268 ? g_0000000141DE7268(0xC0, 8, nullptr) : sub_00000001407E2F70(0xC0, 8, nullptr);
    if (pMemory != nullptr)
    {
        return sub_00000001407E9180(pMemory);
    }
    return nullptr;
}
