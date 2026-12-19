// Ported by tools/clone_port.py from the verified 0x0000000140C80FC0 (sub_0000000140C80FC0): the same code once relocations are masked.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BE488[];   // 0x0000000141802938
void* String_000000014005D060(void* pTo, const void* pFrom);   // 0x000000014005D060
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

struct Object_141102690 { void** pVtable; void* pFirst; char aMember[8]; };

// 0x0000000141396B50
Object_141102690* sub_0000000141396B50(const Object_141102690* pThis, Object_141102690* pCopy)
{
    pCopy->pVtable = g_0000000141717548;
    pCopy->pFirst = pThis->pFirst;
    String_000000014005D060(pCopy->aMember, pThis->aMember);
    pCopy->pVtable = g_00000001417BE488;
    return pCopy;
}
