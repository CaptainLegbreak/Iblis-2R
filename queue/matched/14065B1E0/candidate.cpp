struct Unk14065B1E0Result
{
    __int64 n00;                            // 0x00
    __int64 n08;                            // 0x08
};

struct Unk14065B1E0Inner
{
    Unk14065B1E0Result Get(int nIndex);   // 0x0000000140659E20
};

struct Unk14065B1E0
{
    void* p00;                              // 0x00
    Unk14065B1E0Inner* pInner;              // 0x08

    Unk14065B1E0Result Get(const int& nIndex);
};

// 0x000000014065B1E0
Unk14065B1E0Result Unk14065B1E0::Get(const int& nIndex)
{
    return pInner->Get(nIndex);
}
