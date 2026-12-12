// Constructor: base vtable (0x1417CBD98), the member at +8, then the derived vtable (0x14176C5F0).
extern const void* const g_00000001417CBD98[];   // 0x00000001417CBD98
extern const void* const g_000000014176C5F0[];   // 0x000000014176C5F0

struct sub_00000001411754B0Member;
void sub_0000000140A7CCF0(sub_00000001411754B0Member* pMember);   // 0x0000000140A7CCF0

struct sub_00000001411754B0Strc
{
    const void* const* pVTable;
    char member8[8];
};

// 0x00000001411754B0
void sub_00000001411754B0(sub_00000001411754B0Strc* p)
{
    p->pVTable = g_00000001417CBD98;
    sub_0000000140A7CCF0((sub_00000001411754B0Member*)p->member8);
    p->pVTable = g_000000014176C5F0;
}
