struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct Tag_140AD63A0
{
};

void sub_0000000140AE28B0(void* pLock);   // 0x0000000140AE28B0
void* sub_0000000140AD5730(Tag_140AD63A0 tTag, int* pFlags);   // 0x0000000140AD5730

extern void* g_0000000141F25E08;   // 0x0000000141F25E08
extern CRITICAL_SECTION g_0000000141F25E10;   // 0x0000000141F25E10
extern void* g_0000000141F25E50;   // 0x0000000141F25E50

// Returns the shared instance, creating it when none exists yet.
// 0x0000000140AD63A0
void* sub_0000000140AD63A0()
{
    sub_0000000140AE28B0(&g_0000000141F25E08);
    void* pInstance = g_0000000141F25E50;
    LeaveCriticalSection(&g_0000000141F25E10);
    if (pInstance)
        return pInstance;
    int nFlags = 0;
    Tag_140AD63A0 tTag;
    return sub_0000000140AD5730(tTag, &nFlags);
}
