// Runs 0x14141F220 with the arguments, switches the state at +0x08 to 2 and, when it was not 0 before, stamps the
// time at +0xE8 (0x14122C280 of the current counter 0x140A575F0). Written from the disassembly.

struct sub_000000014141FB10_Object
{
    char _unk0x00[0x8];
    int nState;                                      // +0x08
    char _unk0x0C[0xDC];
    unsigned long long nTimeE8;                      // +0xE8
};

void sub_000000014141F220(sub_000000014141FB10_Object* pObject, void* pArg1, void* pArg2);   // 0x000000014141F220
long long sub_0000000140A575F0();   // 0x0000000140A575F0
unsigned long long sub_000000014122C280(long long nCounter);   // 0x000000014122C280

// 0x000000014141FAD0
void sub_000000014141FAD0(sub_000000014141FB10_Object* pObject, void* pArg1, void* pArg2)
{
    sub_000000014141F220(pObject, pArg1, pArg2);
    const int nPrevious = pObject->nState;
    pObject->nState = 2;
    if (nPrevious)
    {
        pObject->nTimeE8 = sub_000000014122C280(sub_0000000140A575F0());
    }
}
