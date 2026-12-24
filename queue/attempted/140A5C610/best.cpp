struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct Tag_140A5C610
{
};

void sub_0000000140A68B20(void* pLock);   // 0x0000000140A68B20
void* sub_0000000140A5B9A0(Tag_140A5C610 tTag, int* pFlags);   // 0x0000000140A5B9A0

extern void* g_0000000141E36B98;   // 0x0000000141E36B98
extern CRITICAL_SECTION g_0000000141E36BA0;   // 0x0000000141E36BA0
extern void* g_0000000141E36BE0;   // 0x0000000141E36BE0

// Returns the shared instance, creating it when none exists yet.
// 0x0000000140A5C610
void* sub_0000000140A5C610()
{
    sub_0000000140A68B20(&g_0000000141E36B98);
    void* pInstance = g_0000000141E36BE0;
    LeaveCriticalSection(&g_0000000141E36BA0);
    if (pInstance)
        return pInstance;
    int nFlags = 0;
    Tag_140A5C610 tTag;
    return sub_0000000140A5B9A0(tTag, &nFlags);
}
