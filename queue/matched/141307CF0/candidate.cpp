// Ported by tools/clone_port.py from the verified 0x0000000140C05690 (sub_0000000140C05690): the same code once relocations are masked.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141715950[];   // 0x0000000141715950
void* String_000000014005D040(void* pTo, const void* pFrom);   // 0x000000014005D040
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

struct Object_14107E2D0 { void** pVtable; void* pFirst; char aMember[8]; };

// 0x0000000141307CF0
Object_14107E2D0* sub_0000000141307CF0(const Object_14107E2D0* pThis, Object_14107E2D0* pCopy)
{
    pCopy->pVtable = g_000000014162B7F8;
    pCopy->pFirst = pThis->pFirst;
    String_000000014005D040(pCopy->aMember, pThis->aMember);
    pCopy->pVtable = g_0000000141715950;
    return pCopy;
}
