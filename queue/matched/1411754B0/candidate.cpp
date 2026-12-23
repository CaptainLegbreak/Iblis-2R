// Destructor: derived vtable, member destructor, then base vtable.
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

struct Unk1411754B0 { void** pVtbl; char aMember[0x08]; };

// 0x00000001411754B0
void sub_00000001411754B0(Unk1411754B0* pThis)
{
    pThis->pVtbl = g_00000001417CBD98;
    sub_0000000140A7CCF0(pThis->aMember);
    pThis->pVtbl = (void**)((char*)g_000000014176C5F0);
}
