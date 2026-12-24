struct D2Block1409B85D0Strc
{
    long long n[4];                     // 0x00
};

// 0x00000001409B85D0
void sub_00000001409B85D0(void* pUnused, char* pBase, unsigned int nOffset, const D2Block1409B85D0Strc* pBlock)
{
    *(D2Block1409B85D0Strc*)(pBase + nOffset) = *pBlock;
}
