extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BE518[];   // 0x00000001417BE518
struct Record_1410FE5D0;
Record_1410FE5D0* sub_00000001410FE5D0(Record_1410FE5D0* pThis, const Record_1410FE5D0* pOther);   // 0x00000001410FE5D0

struct Object_1411026F0 { void** pVtable; void* pFirst; char aMember[8]; };

// 0x00000001411026F0
Object_1411026F0* sub_00000001411026F0(const Object_1411026F0* pThis, Object_1411026F0* pCopy)
{
    pCopy->pVtable = g_0000000141717548;
    pCopy->pFirst = pThis->pFirst;
    ((void*)sub_00000001410FE5D0((Record_1410FE5D0*)pCopy->aMember, (const Record_1410FE5D0*)pThis->aMember));
    pCopy->pVtable = g_00000001417BE518;
    return pCopy;
}
