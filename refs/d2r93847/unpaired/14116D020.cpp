// Runs 0x14116CEB0 for both members (+0x00 with the first pair, +0x08 with pArg4 and nArg5). Written from the
// disassembly.

struct sub_000000014116D020_Object
{
    void* pFirst;                                    // +0x00
    void* pSecond;                                   // +0x08
};

void sub_000000014116CEB0(void* pObject, void* pArg, int nArg);   // 0x000000014116CEB0

// 0x000000014116D020
void sub_000000014116D020(sub_000000014116D020_Object* pObject, void* pArg2, int nArg3, void* pArg4, int nArg5)
{
    sub_000000014116CEB0(pObject->pFirst, pArg2, nArg3);
    sub_000000014116CEB0(pObject->pSecond, pArg4, nArg5);
}
