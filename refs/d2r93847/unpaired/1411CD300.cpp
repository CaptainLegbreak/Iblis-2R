// Detaches from the owner (+0x18): 0x1411E4B70 on its list (+0x478) with the link at +0x38; then clears it. Written
// from the disassembly.

void sub_00000001411E4B70(void* pList, void* pLink, int nFlags);   // 0x00000001411E4B70

struct sub_00000001411CD300_Object
{
    char _unk0x00[0x18];
    unsigned char* pOwner;                           // +0x18
    char _unk0x20[0x18];
    unsigned char aLink[0x8];                        // +0x38
};

// 0x00000001411CD300
void sub_00000001411CD300(sub_00000001411CD300_Object* pObject)
{
    if (pObject->pOwner)
        sub_00000001411E4B70(pObject->pOwner + 0x478, pObject->aLink, 0);
    pObject->pOwner = nullptr;
}
