// Constructor: clears +0x00, initialises the member at +0x08 (0x140CBBEF0) and clears the two pointers and the int after it.
// Written from the disassembly as a plain function.

struct sub_0000000140C50380_Object
{
    void* p00;                                       // +0x00
    unsigned char aMember[0x20 - 0x8];               // +0x08
    void* pFirst;                                    // +0x20
    void* pSecond;
    int nCount;
};

void sub_0000000140CBBEF0(void* pMember);   // 0x0000000140CBBEF0

// 0x0000000140C50380
sub_0000000140C50380_Object* sub_0000000140C50380(sub_0000000140C50380_Object* pObject)
{
    pObject->p00 = nullptr;
    sub_0000000140CBBEF0(pObject->aMember);
    pObject->pFirst = nullptr;
    pObject->pSecond = nullptr;
    pObject->nCount = 0;
    return pObject;
}
