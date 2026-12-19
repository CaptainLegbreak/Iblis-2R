// Ported from D2R 93847 0x000000014028D130 by tools/port93847.py (pair: same code, exact). The 93847 comments below are kept.
// SkillDesc.cpp: forwards arguments 2, 3, 4, 7, 8 and 10 to 0x14028D160. Written from the disassembly.

void sub_0000000140206270(void* pArg1, void* pArg2, void* pArg3, int nArg4, void* pArg5, void* pArg6);   // 0x0000000140206270

// 0x0000000140206470
void sub_0000000140206470(void* pArg1, void* pArg2, void* pArg3, void* pArg4, void* pArg5, void* pArg6, int nArg7, void* pArg8, void* pArg9, void* pArg10)
{
    sub_0000000140206270(pArg2, pArg3, pArg4, nArg7, pArg8, pArg10);
}
