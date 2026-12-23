extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* pCriticalSection);
extern void* g_000000014175D700[];   // 0x000000014175D700
extern void* g_000000014175D988[];   // 0x000000014175D988
extern char g_000000014175DB80[];   // 0x000000014175DB80
void sub_0000000140933F10(void* pThis);   // 0x0000000140933F10
struct Object_1409345E0;
void sub_00000001409345E0(Object_1409345E0* pObject);   // 0x00000001409345E0
void sub_00000001407E8880(void* pThis);   // 0x00000001407E8880
struct sub_0000000140933A30_Member { void** pVtbl; };
struct sub_0000000140933A30_Obj { void** pVtbl; char pad[0x28]; char aLock1[0x28]; char aList[0x10]; char aLock2[0x28]; char pad2[8]; sub_0000000140933A30_Member member; };

// 0x0000000140933A30
void sub_0000000140933A30(sub_0000000140933A30_Obj* pThis)
{
    pThis->pVtbl = g_000000014175D700;
    sub_0000000140933F10(pThis);
    sub_0000000140933A30_Member* pMember = &pThis->member;
    pMember->pVtbl = g_000000014175D988;
    sub_00000001409345E0((Object_1409345E0*)pMember);
    DeleteCriticalSection(pThis->aLock2);
    sub_00000001407E8880(pThis->aList);
    DeleteCriticalSection(pThis->aLock1);
    pThis->pVtbl = (void**)g_000000014175DB80;
}
