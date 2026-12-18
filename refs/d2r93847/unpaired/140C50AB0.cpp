// Constructor: clears +0x00, initialises the member at +0x08 (0x140C3D250) and clears the two pointers and the int after it.
// Written from the disassembly as a plain function.

struct sub_0000000140C50AB0_Object
{
    void* p00;                                       // +0x00
    unsigned char aMember[0x60 - 0x8];               // +0x08
    void* pFirst;                                    // +0x60
    void* pSecond;
    int nCount;
};

void sub_0000000140C3D250(void* pMember);   // 0x0000000140C3D250

// 0x0000000140C50AB0
sub_0000000140C50AB0_Object* sub_0000000140C50AB0(sub_0000000140C50AB0_Object* pObject)
{
    pObject->p00 = nullptr;
    sub_0000000140C3D250(pObject->aMember);
    pObject->pFirst = nullptr;
    pObject->pSecond = nullptr;
    pObject->nCount = 0;
    return pObject;
}
