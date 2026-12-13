struct D2Object140F14360Strc
{
    void* p0;                           // 0x00
    int n8;                             // 0x08
    int nC;                             // 0x0C

    D2Object140F14360Strc& Assign(const D2Object140F14360Strc& tOther);
};

// 0x0000000140F14360
D2Object140F14360Strc& D2Object140F14360Strc::Assign(const D2Object140F14360Strc& tOther)
{
    p0 = tOther.p0;
    n8 = tOther.n8;
    nC = tOther.nC;
    return *this;
}
