typedef void* (*AllocHook_140F97F90)(unsigned long long nSize, unsigned long long nAlign, unsigned long long nFlags);

extern AllocHook_140F97F90 g_0000000141DE7268;   // 0x0000000141DE7268

void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, unsigned long long nFlags);   // 0x00000001407E2F70
void sub_0000000140F9A600(void* pObject);   // 0x0000000140F9A600

// 0x0000000140F97F90
void sub_0000000140F97F90()
{
    void* pObject;
    if (g_0000000141DE7268 != nullptr)
    {
        pObject = g_0000000141DE7268(0x1f8, 8, 0);
    }
    else
    {
        pObject = sub_00000001407E2F70(0x1f8, 8, 0);
    }
    if (pObject != nullptr)
    {
        sub_0000000140F9A600(pObject);
    }
}
