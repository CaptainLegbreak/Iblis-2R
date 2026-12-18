// Runs 0x14064C440 on the int vector at +0x38028 of the block 0x140E21140 returns, at its end, with the value 8.
// Written from the disassembly.

struct sub_000000014079B2B0_IntVector
{
    int* pData;                                      // +0x00
    unsigned long long nSize;                        // +0x08
};

struct sub_000000014079B2B0_Value
{
    int nValue;                                      // +0x00
    int nExtra;                                      // +0x04
};

unsigned char* sub_0000000140E21140();   // 0x0000000140E21140
void sub_000000014064C440(sub_000000014079B2B0_IntVector* pVector, int* pWhere, int* pValue, int* pExtra);   // 0x000000014064C440

// 0x000000014079B2B0
void sub_000000014079B2B0(void* pUnused)
{
    sub_000000014079B2B0_IntVector* pVector = reinterpret_cast<sub_000000014079B2B0_IntVector*>(sub_0000000140E21140() + 0x38028);
    sub_000000014079B2B0_Value tValue;
    tValue.nValue = 8;
    sub_000000014064C440(pVector, pVector->pData + pVector->nSize, &tValue.nValue, &tValue.nExtra);
}
