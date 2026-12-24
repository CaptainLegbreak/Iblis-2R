struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern void* g_00000001416C3860[];   // 0x00000001416C3860
extern void* g_00000001416872C0[];   // 0x00000001416872C0

struct Object_0000000140EE5D10
{
    void** pVtable;
    char pad8[0x30];
    char aMember[0x10];
    CRITICAL_SECTION tLock;
};
void sub_0000000140EE5E60(Object_0000000140EE5D10* pObject);   // 0x0000000140EE5E60
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_0000000140777760(void* pMember);   // 0x0000000140777760

// 0x0000000140EE5D10
void sub_0000000140EE5D10(Object_0000000140EE5D10* pObject)
{
    pObject->pVtable = g_00000001416C3860;
    sub_0000000140EE5E60(pObject);
    DeleteCriticalSection(&pObject->tLock);
    sub_0000000140777760(pObject->aMember);
    pObject->pVtable = g_00000001416872C0;
}
