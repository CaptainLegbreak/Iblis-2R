struct D2Block140A2B1E0Strc
{
    long long n[4];                     // 0x00
};

// 0x0000000140A2B1E0
void sub_0000000140A2B1E0(void* pUnused, char* pBase, unsigned int nOffset, const D2Block140A2B1E0Strc* pBlock)
{
    *(D2Block140A2B1E0Strc*)(pBase + nOffset) = *pBlock;
}
