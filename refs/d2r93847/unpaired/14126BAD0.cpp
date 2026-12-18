// Visits the members at +0x08 and +0x10 with the visitor (0x141263FF0). Written from the disassembly.

void sub_0000000141263FF0(void* pVisitor, void* pMember);   // 0x0000000141263FF0

// 0x000000014126BAD0
void sub_000000014126BAD0(unsigned char* pObject, void* pVisitor)
{
    sub_0000000141263FF0(pVisitor, pObject + 8);
    sub_0000000141263FF0(pVisitor, pObject + 0x10);
}
