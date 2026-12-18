// Hands the record at +0x420 to 0x141048230 with the owner at +0xA0, then clears +0x428 and +0x430. Written from
// the disassembly.

struct sub_0000000141075370_Object
{
    char _unk0x000[0xA0];
    void* pOwner;                                    // +0xA0
    char _unk0x0A8[0x378];
    unsigned char aRecord[0x8];                      // +0x420
    void* p428;                                      // +0x428
    int n430;                                        // +0x430
};

void sub_0000000141048230(void* pOwner, void* pRecord);   // 0x0000000141048230

// 0x0000000141075370
void sub_0000000141075370(sub_0000000141075370_Object* pObject)
{
    sub_0000000141048230(pObject->pOwner, pObject->aRecord);
    pObject->p428 = nullptr;
    pObject->n430 = 0;
}
