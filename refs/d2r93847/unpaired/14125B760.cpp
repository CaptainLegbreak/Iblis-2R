// 0x000000014125B760  destructor (D2R-only)
// Written as a plain function: the derived vtable (0x141EA50C0), the member at +0x30 destroyed (0x1402A3680), the
// base vtable (0x141E30150), then the base's member at +0x10 destroyed the same way.

struct Unk_14125B760
{
    const void* pVtable;                               // +0x00
    char _unk0x08[0x08];
    char tBaseMember[0x20];                            // +0x10
    char tMember[0x20];                                // +0x30
};

extern const void* const g_0000000141EA50C0;   // 0x0000000141EA50C0
extern const void* const g_0000000141E30150;   // 0x0000000141E30150

void sub_00000001402A3680(void* pMember);   // 0x00000001402A3680

// 0x000000014125B760
void sub_000000014125B760(Unk_14125B760* pThis)
{
    pThis->pVtable = &g_0000000141EA50C0;
    sub_00000001402A3680(pThis->tMember);
    pThis->pVtable = &g_0000000141E30150;
    sub_00000001402A3680(pThis->tBaseMember);
}
