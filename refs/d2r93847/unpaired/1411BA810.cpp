// D2R-only: resets the vtable, destroys the member at +0x50, then runs the base cleanup. Written from the disassembly.

struct Unk_1411BA810
{
    const void* pVtable;   // +0x00
};

extern const void* const g_0000000141E8BD80;   // 0x0000000141E8BD80

void sub_0000000140078D20_DeleteLock(void* pMember);   // 0x0000000140078D20
// iblis: differs folded (identical-COMDAT) function, called here as the +0x50 member's destructor with that member
void sub_00000001411BA260(void* pThis);   // 0x00000001411BA260

// 0x00000001411BA810
void sub_00000001411BA810(Unk_1411BA810* pThis)
{
    pThis->pVtable = &g_0000000141E8BD80;
    sub_0000000140078D20_DeleteLock(reinterpret_cast<char*>(pThis) + 0x50);
    sub_00000001411BA260(pThis);
}
