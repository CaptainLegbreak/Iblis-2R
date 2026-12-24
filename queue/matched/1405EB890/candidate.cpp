struct Unk1405EB890Result
{
    __int64 n00;                            // 0x00
    __int64 n08;                            // 0x08
};

struct Unk1405EB890Inner
{
    Unk1405EB890Result Get(int nIndex);   // 0x00000001405EA4D0
};

struct Unk1405EB890
{
    void* p00;                              // 0x00
    Unk1405EB890Inner* pInner;              // 0x08

    Unk1405EB890Result Get(const int& nIndex);
};

// 0x00000001405EB890
Unk1405EB890Result Unk1405EB890::Get(const int& nIndex)
{
    return pInner->Get(nIndex);
}
