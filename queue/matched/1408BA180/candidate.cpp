// Fills the target with 0.0f (4-byte elements) through sub_0000000140794DB0; returns 0.
struct Args1408BA180
{
    char unk0x00[0x20];
    void* pTarget;      // +0x20
    int nCount;         // +0x28
};

void sub_0000000140794DB0(void* pData, const void* pValue, unsigned int nCount, unsigned int nSize);   // 0x0000000140794DB0

// 0x00000001408BA180
int sub_00000001408BA180(void* pUnused, Args1408BA180* pArgs)
{
    float fZero = 0.0f;
    sub_0000000140794DB0(pArgs->pTarget, (const void*)&fZero, pArgs->nCount, 4);
    return 0;
}
