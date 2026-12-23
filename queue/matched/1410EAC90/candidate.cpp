// Written by port/gen2.py from the disassembly.

struct Object_00000001410EAD40;
struct Desc_00000001410EAD40;
Object_00000001410EAD40* sub_00000001410EAD40(Object_00000001410EAD40* pThis, const Desc_00000001410EAD40* pDesc);   // 0x00000001410EAD40

// 0x00000001410EAC90
void sub_00000001410EAC90(char* pThis, void* pOther)
{
    sub_00000001410EAD40((Object_00000001410EAD40*)pOther, (const Desc_00000001410EAD40*)(pThis + 8));
}
