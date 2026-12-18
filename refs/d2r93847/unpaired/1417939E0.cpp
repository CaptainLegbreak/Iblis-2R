// D2R-only: forwards the owned object with the addresses of its four sub-records. Written from the disassembly.

struct Unk_1417939E0
{
    void* pVtable;                                   // +0x00
    void* pObject;                                   // +0x08
    char tRecord1[0x28];                             // +0x10
    char tRecord2[0x28];                             // +0x38
    char tRecord3[0x28];                             // +0x60
    char tRecord4[0x8];                              // +0x88
};

void* sub_000000014179AD80(void* pObject, void* pRecord1, void* pRecord2, void* pRecord3, void* pRecord4);   // 0x000000014179AD80

// 0x00000001417939E0
void* sub_00000001417939E0(Unk_1417939E0* pThis)
{
    return sub_000000014179AD80(pThis->pObject, pThis->tRecord1, pThis->tRecord2, pThis->tRecord3, pThis->tRecord4);
}
