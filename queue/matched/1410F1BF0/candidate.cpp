// Destructor: derived vtable, member destructor, then base vtable.
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
extern void* g_00000001416DE220[];   // 0x00000001416DE220
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

struct Unk1410F1BF0 { void** pVtbl; char aMember[0x08]; };

// 0x00000001410F1BF0
void sub_00000001410F1BF0(Unk1410F1BF0* pThis)
{
    pThis->pVtbl = g_00000001416DE220;
    sub_0000000140A02FE0(pThis->aMember);
    pThis->pVtbl = (void**)((char*)g_000000014167F0C8);
}
