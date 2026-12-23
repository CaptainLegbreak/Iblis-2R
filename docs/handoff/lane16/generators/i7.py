import itertools,sys,re; sys.path.insert(0,'/root/s/tx'); import i4,i5
NEWD=i5.NEWD; OLDD=i5.OLDD
def fb():
    V='140FB57F0'
    for k,s in i4.fb():
        s=i5.two(s,V)
        T='''// A temporary that is only given up.
struct Temp_140FB57F0
{
    Shared_0000000140614050* p;             // 0x00

    __forceinline Temp_140FB57F0() : p(nullptr) {}
    __forceinline ~Temp_140FB57F0()
    {
        if (p && p->Drop())
            p->Delete();
    }
    __forceinline Ref_140FB57F0&& Move() { return reinterpret_cast<Ref_140FB57F0&&>(*this); }
};
struct Loader_140FB57F0
'''
        s=s.replace('struct Loader_140FB57F0\n',T,1)
        yield k+'a',s.replace('pOwner->tLoaded = Ref_140FB57F0();','pOwner->tLoaded = Temp_140FB57F0().Move();')
def e3():
    V='1407E32A0'
    for bh,std in itertools.product((0,1),(True,False)):
        s=i5.two(i4.base(V,bh,std),V)
        s+='''Ref_@* sub_00000001407E4900(Ref_@* pText, const char* szText);   // 0x00000001407E4900

// A text made from characters.
struct Raw_@
{
    Shared_0000000140614050* p;             // 0x00

    __forceinline ~Raw_@()
    {
        if (p)
            p->Release();
    }
};
__forceinline Ref_@ Make_@(const char* szText)
{
    Raw_@ tRaw;
    return Ref_@((Ref_@&&)*sub_00000001407E4900(reinterpret_cast<Ref_@*>(&tRaw), szText));
}
struct Text_@
{
    Shared_0000000140614050* p;             // 0x00

    // One path below another.
    __forceinline Text_@(const Ref_@& a, const Text_@& b) : p(a.p)
    {
        if (p)
            p->AddRef();
        const Name_@* pName = static_cast<const Name_@*>(b.p);
        if (HasText_@(pName))
        {
            unsigned int nLength = pName->nLength & 0x3FFFFFFF;
            const char* pText = pName->aText;
            if (pName->nLength < 0)
                pText = *(const char* const*)pText;
            reinterpret_cast<Ref_@*>(this)->sub_00000001407E5090(pText, nLength);
        }
    }
    __forceinline ~Text_@()
    {
        if (p && p->Drop())
            p->Delete();
    }
    Ref_@ sub_00000001407E5EB0(char cFrom, char cTo) const;   // 0x00000001407E5EB0
    Ref_@ sub_00000001407E32A0() const;
};

// The name of a package's index, with its blanks replaced.
// 0x00000001407E32A0
@B@
'''
        B=['''Ref_@ Text_@::sub_00000001407E32A0() const
{
    Text_@ tWhole(Make_@("_pksi_"), *this);
    return tWhole.sub_00000001407E5EB0(' ', '_');
}''','''Ref_@ Text_@::sub_00000001407E32A0() const
{
    return Text_@(Make_@("_pksi_"), *this).sub_00000001407E5EB0(' ', '_');
}''','''Ref_@ Text_@::sub_00000001407E32A0() const
{
    Raw_@ tRaw;
    Ref_@ tFirst((Ref_@&&)*sub_00000001407E4900(reinterpret_cast<Ref_@*>(&tRaw), "_pksi_"));
    Text_@ tWhole(tFirst, *this);
    return tWhole.sub_00000001407E5EB0(' ', '_');
}''']
        for bi,b in enumerate(B): yield '%d%d%d'%(bh,std,bi),s.replace('@B@',b).replace('@',V)
