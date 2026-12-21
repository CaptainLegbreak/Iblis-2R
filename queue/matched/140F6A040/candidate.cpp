struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern void* g_00000001417B0E60[];   // 0x00000001417B0E60
// iblis: differs legacy source spelling; ABI-identical to the verified type
extern void* g_00000001417743D0[];   // 0x00000001417743D0
// iblis: differs legacy source spelling; ABI-identical to the verified type

struct Object_0000000140F6A040
{
    void** pVtable;
    char pad8[0x30];
    char aMember[0x10];
    CRITICAL_SECTION tLock;
};
void sub_0000000140F6A190(Object_0000000140F6A040* pObject);   // 0x0000000140F6A190
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_00000001407E8880(void* pMember);   // 0x00000001407E8880

// 0x0000000140F6A040
void sub_0000000140F6A040(Object_0000000140F6A040* pObject)
{
    pObject->pVtable = g_00000001417B0E60;
    sub_0000000140F6A190(pObject);
    DeleteCriticalSection(&pObject->tLock);
    sub_00000001407E8880(pObject->aMember);
    pObject->pVtable = g_00000001417743D0;
}
