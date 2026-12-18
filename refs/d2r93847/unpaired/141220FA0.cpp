// Constructor: clears the pointers at +0x00 and +0x08, constructs the member at +0x10 (0x14121BA70 with 0), clears
// the flag at +0x20 and the pointer at +0x18. Written from the disassembly.

struct sub_0000000141220FA0_Object
{
    void* p00;                                       // +0x00
    void* p08;                                       // +0x08
    unsigned char aMember10[0x8];                    // +0x10
    void* p18;                                       // +0x18
    bool b20;                                        // +0x20
};

void sub_000000014121BA70(void* pMember, int nValue);   // 0x000000014121BA70

// 0x0000000141220FA0
void sub_0000000141220FA0(sub_0000000141220FA0_Object* pObject)
{
    pObject->p00 = nullptr;
    pObject->p08 = nullptr;
    sub_000000014121BA70(pObject->aMember10, 0);
    pObject->b20 = false;
    pObject->p18 = nullptr;
}
