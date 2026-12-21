struct CRITICAL_SECTION_140F71CE0
{
    char aData[0x28];
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_140F71CE0* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_140F71CE0* pSection);

struct Object_140F71CE0
{
    void* pVtable;                  // 0x00
    int n08;                        // 0x08
    int n0C;                        // 0x0C
    int n10;                        // 0x10
    short n14;                      // 0x14
    char aPad16[2];
    int n18;                        // 0x18
    char aPad1C[0x1C];
    unsigned long long q38;         // 0x38
    unsigned long long q40;         // 0x40
    unsigned long long q48;         // 0x48
    unsigned long long q50;         // 0x50
    unsigned long long q58;         // 0x58
    char aPad60[0x10];
    unsigned long long q70;         // 0x70
    unsigned long long q78;         // 0x78
};

extern CRITICAL_SECTION_140F71CE0 g_0000000141E2A238;   // 0x0000000141E2A238
extern void* g_0000000141DEA108;   // 0x0000000141DEA108
extern void* g_0000000141E0EE50;   // 0x0000000141E0EE50
extern void* g_0000000141E0EE58;   // 0x0000000141E0EE58
extern char g_00000001417B1758;   // 0x00000001417B1758

void* sub_0000000140F71980(void* pObject);   // 0x0000000140F71980
void sub_00000001407EEF60(void* pContext, void* pFirst, void* pSecond, void* pThird);   // 0x00000001407EEF60

// 0x0000000140F71CE0
Object_140F71CE0* sub_0000000140F71CE0(Object_140F71CE0* pObject)
{
    EnterCriticalSection(&g_0000000141E2A238);
    bool bActive = g_0000000141DEA108 != nullptr;
    LeaveCriticalSection(&g_0000000141E2A238);
    if (bActive)
    {
        void* pFirst = g_0000000141E0EE50;
        if (pFirst == nullptr)
            pFirst = sub_0000000140F71980(pObject);
        sub_00000001407EEF60(pObject, pFirst, g_0000000141E0EE58, pObject);
    }
    *(int*)((char*)pObject + 0x08) = 0;
    *(int*)((char*)pObject + 0x0C) = 0;
    *(int*)((char*)pObject + 0x18) = 0;
    *(int*)((char*)pObject + 0x10) = 0;
    *(short*)((char*)pObject + 0x14) = 0;
    *(void**)pObject = &g_00000001417B1758;
    *(unsigned long long*)((char*)pObject + 0x38) = 0;
    *(unsigned long long*)((char*)pObject + 0x40) = 0;
    *(unsigned long long*)((char*)pObject + 0x48) = 0;
    *(unsigned long long*)((char*)pObject + 0x50) = 0;
    *(unsigned long long*)((char*)pObject + 0x58) = 0;
    *(unsigned long long*)((char*)pObject + 0x70) = 0;
    *(unsigned long long*)((char*)pObject + 0x78) = 0;
    return pObject;
}
