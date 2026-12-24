extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* pCriticalSection);
extern void* g_00000001416708B8[];   // 0x00000001416708B8
extern void* g_0000000141670B18[];   // 0x0000000141670B18
extern char g_0000000141670DE8[];   // 0x0000000141670DE8
void sub_00000001408C26A0(void* pThis);   // 0x00000001408C26A0
struct Object_1408C2D70;
void sub_00000001408C2D70(Object_1408C2D70* pObject);   // 0x00000001408C2D70
void sub_0000000140777760(void* pThis);   // 0x0000000140777760
struct sub_00000001408C21C0_Member { void** pVtbl; };
struct sub_00000001408C21C0_Obj { void** pVtbl; char pad[0x28]; char aLock1[0x28]; char aList[0x10]; char aLock2[0x28]; char pad2[8]; sub_00000001408C21C0_Member member; };

// 0x00000001408C21C0
void sub_00000001408C21C0(sub_00000001408C21C0_Obj* pThis)
{
    pThis->pVtbl = g_00000001416708B8;
    sub_00000001408C26A0(pThis);
    sub_00000001408C21C0_Member* pMember = &pThis->member;
    pMember->pVtbl = g_0000000141670B18;
    sub_00000001408C2D70((Object_1408C2D70*)pMember);
    DeleteCriticalSection(pThis->aLock2);
    sub_0000000140777760(pThis->aList);
    DeleteCriticalSection(pThis->aLock1);
    pThis->pVtbl = (void**)g_0000000141670DE8;
}
