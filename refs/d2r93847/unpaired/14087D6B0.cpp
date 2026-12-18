struct sub_000000014087D6B0_Self
{
    void* pFirst;                                    // +0x00
    void* pSecond;                                   // +0x08
};

struct sub_000000014087D6B0_Flags
{
    sub_000000014087D6B0_Flags(unsigned long long nInitial) : nValue(nInitial)
    {
    }

    unsigned long long nValue;
};

void* sub_0000000141234360(void* pResult, const sub_000000014087D6B0_Flags& tFlags, void* pFirst, void* pSecond);   // 0x0000000141234360

// 0x000000014087D6B0
void* sub_000000014087D6B0(sub_000000014087D6B0_Self* pSelf, void* pResult)
{
    return sub_0000000141234360(pResult, sub_000000014087D6B0_Flags(0x404), pSelf->pFirst, pSelf->pSecond);
}
