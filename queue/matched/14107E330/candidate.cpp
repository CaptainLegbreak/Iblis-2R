extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D0E48[];   // 0x00000001416D0E48
struct Record_14107A130;
Record_14107A130* sub_000000014107A130(Record_14107A130* pThis, const Record_14107A130* pOther);   // 0x000000014107A130

struct Object_14107E330 { void** pVtable; void* pFirst; char aMember[8]; };

// 0x000000014107E330
Object_14107E330* sub_000000014107E330(const Object_14107E330* pThis, Object_14107E330* pCopy)
{
    pCopy->pVtable = g_000000014162B7F8;
    pCopy->pFirst = pThis->pFirst;
    ((void*)sub_000000014107A130((Record_14107A130*)pCopy->aMember, (const Record_14107A130*)pThis->aMember));
    pCopy->pVtable = g_00000001416D0E48;
    return pCopy;
}
