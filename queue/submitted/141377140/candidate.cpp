extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417FF898[];   // 0x00000001417FF898
void Payload_140C2D9A0(void* pTo, const void* pFrom);   // 0x000000014005D060

struct Object_141102690 { void** pVtable; void* pFirst; char aMember[8]; };

// 0x0000000141377140
Object_141102690* sub_0000000141377140(const Object_141102690* pThis, Object_141102690* pCopy)
{
    pCopy->pVtable = g_0000000141717548;
    pCopy->pFirst = pThis->pFirst;
    Payload_140C2D9A0(pCopy->aMember, pThis->aMember);
    pCopy->pVtable = g_00000001417FF898;
    return pCopy;
}
