struct D2Object140E90030Strc
{
    void* p0;                           // 0x00
    int n8;                             // 0x08
    int nC;                             // 0x0C

    D2Object140E90030Strc& Assign(const D2Object140E90030Strc& tOther);
};

// 0x0000000140E90030
D2Object140E90030Strc& D2Object140E90030Strc::Assign(const D2Object140E90030Strc& tOther)
{
    p0 = tOther.p0;
    n8 = tOther.n8;
    nC = tOther.nC;
    return *this;
}
