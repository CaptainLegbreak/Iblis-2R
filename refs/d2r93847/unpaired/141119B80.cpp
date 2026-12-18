// Builds the pair (+0xA5, +0x08) of the object on the stack and passes it to 0x14113AB30 with the result; returns
// the result. Written from the disassembly.

struct sub_0000000141119B80_Pair
{
    void* pFirst;                                    // +0x00
    void* pSecond;                                   // +0x08
};

void sub_000000014113AB30(sub_0000000141119B80_Pair* pPair, void* pResult);   // 0x000000014113AB30

// 0x0000000141119B80
void* sub_0000000141119B80(unsigned char* pObject, void* pResult)
{
    sub_0000000141119B80_Pair tPair;
    tPair.pFirst = pObject + 0xA5;
    tPair.pSecond = pObject + 8;
    sub_000000014113AB30(&tPair, pResult);
    return pResult;
}
