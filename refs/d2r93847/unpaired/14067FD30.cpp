// D2R-only: whether the list from pNode on holds an entry with the id. Written from the disassembly.

struct Unk_14067FD30_Node
{
    char _unk0x00[0x18];
    int nId;                                         // +0x18
    char _unk0x1C[0x4];
    Unk_14067FD30_Node* pNext;                       // +0x20
};

// 0x000000014067FD30
bool sub_000000014067FD30(void* pThis, int nId, Unk_14067FD30_Node* pNode)
{
    return pNode && (pNode->nId == nId || sub_000000014067FD30(pThis, nId, pNode->pNext));
}
