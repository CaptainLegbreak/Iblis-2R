// Destructor: derived vtable, member destructor, then base vtable.
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

struct Unk1411760A0 { void** pVtbl; char aMember[0x08]; };

// 0x00000001411760A0
void sub_00000001411760A0(Unk1411760A0* pThis)
{
    pThis->pVtbl = g_00000001417CBF80;
    sub_0000000140A7CCF0(pThis->aMember);
    pThis->pVtbl = (void**)((char*)g_000000014176C5F0);
}
