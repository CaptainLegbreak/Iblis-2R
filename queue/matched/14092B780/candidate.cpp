// Fills the target with 0.0f (4-byte elements) through sub_0000000140805ED0; returns 0.
struct Args14092B780
{
    char unk0x00[0x10];
    void* pTarget;      // +0x10
    int nCount;         // +0x18
};

void sub_0000000140805ED0(void* pData, const void* pValue, unsigned int nCount, unsigned int nSize);   // 0x0000000140805ED0

// 0x000000014092B780
int sub_000000014092B780(void* pUnused, Args14092B780* pArgs)
{
    float fZero = 0.0f;
    sub_0000000140805ED0(pArgs->pTarget, (const void*)&fZero, pArgs->nCount, 4);
    return 0;
}
