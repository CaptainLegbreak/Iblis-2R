// Constructor body: zeroes +0x00, +0x08 and +0x18 and initialises the member at +0x10 (0x14121BAD0). Written from
// the disassembly.

struct sub_0000000141220F50_Object
{
    void* p00;                                       // +0x00
    void* p08;                                       // +0x08
    unsigned char aMember10[0x8];                    // +0x10
    void* p18;                                       // +0x18
};

void sub_000000014121BAD0(void* pMember);   // 0x000000014121BAD0

// 0x0000000141220F50
void sub_0000000141220F50(sub_0000000141220F50_Object* pObject)
{
    pObject->p00 = nullptr;
    pObject->p08 = nullptr;
    sub_000000014121BAD0(pObject->aMember10);
    pObject->p18 = nullptr;
}
