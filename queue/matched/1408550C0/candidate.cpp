void sub_000000014088CB40(void* pTarget, const char* pFirst, const char* pSecond, const int* pValue);   // 0x000000014088CB40

struct Holder_1408550C0
{
    char aPadding[0xA0];
    char aTarget[8];
};

// 0x00000001408550C0
Holder_1408550C0* sub_00000001408550C0(Holder_1408550C0* pHolder, int nValue)
{
    char nSecond = 0;
    char nFirst = 2;
    sub_000000014088CB40(pHolder->aTarget, &nFirst, &nSecond, &nValue);
    return pHolder;
}
