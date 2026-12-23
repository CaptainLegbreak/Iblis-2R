import itertools,sys; sys.path.insert(0,'/root/s/tx'); import lib
SR='''
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;       // 0x00
};
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

'''
def base(V,bh,std):
    s=lib.base(V,bh,std); i=s.index('// A name, below a node'); 
    i=s.index('struct Node_'+V); s=s[:i]
    s=s.replace('struct Ref_%s\n'%V,SR.strip('\n')+'\n\nstruct Ref_%s\n'%V,1)
    s=s.replace('    __forceinline ~Ref_','''    __forceinline Ref_@(Ref_@&& t) : p(nullptr) { *this = (Ref_@&&)t; }
    __forceinline Ref_@& operator=(Ref_@&& t)
    {
        Shared_0000000140614050* pOld = p;
        p = t.p;
        t.p = pOld;
        t.Set(nullptr);
        return *this;
    }
    __forceinline void Set(Shared_0000000140614050* pNew) { sub_000000014061D0E0(reinterpret_cast<SharedRef_0000000140614050*>(this), pNew); }
    __forceinline const Name_@* Name() const { return static_cast<const Name_@*>(p); }
    __forceinline ~Ref_'''.replace('@',V),1)
    return s
def fb():
    V='140FB57F0'
    T='''struct Loader_@
{
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28();
    virtual Ref_@ Load(const Ref_@& tName, int nArg);   // 0x30
    virtual void v38(); virtual void v40(); virtual void v48();
    virtual bool Has(const Ref_@& tName, int nArg);   // 0x50
};
struct Context_@
{
    virtual void v00();
    virtual Loader_@** Loaders();   // 0x08
};
struct Owner_@
{
    char unk0x00[0x40];
    Context_@* pContext;            // 0x040
    char unk0x48[0x144 - 0x48];
    int nKind;                              // 0x144
    Shared_0000000140614050* pText;         // 0x148
    Ref_@ tName;                    // 0x150
    char unk0x158[0x178 - 0x158];
    Ref_@ tLoaded;                  // 0x178
};
void sub_00000001407E4EC0(Ref_@* pText);   // 0x00000001407E4EC0
void sub_0000000140FB5D70(Owner_@* pOwner);   // 0x0000000140FB5D70
void sub_00000001407EC940(Owner_@* pOwner);   // 0x00000001407EC940

// Fetches the text again: from what the name leads to, or from the text itself with its escapes resolved.
// 0x0000000140FB57F0
bool sub_0000000140FB57F0(Owner_@* pOwner)
{
    pOwner->tLoaded = Ref_@();
    if (pOwner->nKind == 1)
    {
        if (HasText_@(pOwner->tName.Name()))
        {
            Loader_@* pLoader = *pOwner->pContext->Loaders();
            if (pLoader->Has(pOwner->tName, 0))
                pOwner->tLoaded = pLoader->Load(pOwner->tName, 0);
        }
    }
    else
    {
        pOwner->tLoaded.Set(pOwner->pText);
        sub_00000001407E4EC0(&pOwner->tLoaded);
    }
    sub_0000000140FB5D70(pOwner);
    sub_00000001407EC940(pOwner);
    return true;
}
'''
    for bh,std,k in itertools.product((0,1),(True,False),(0,1)):
        t=T
        if k: t=t.replace('*pOwner->pContext->Loaders();','pOwner->pContext->Loaders()[0];').replace('Loader_@* pLoader','Loader_@* const pLoader')
        yield '%d%d%d'%(bh,std,k),(base(V,bh,std)+t).replace('@',V)
def e3():
    V='1407E32A0'
    T='''Ref_@* sub_00000001407E4900(Ref_@* pText, const char* szText);   // 0x00000001407E4900
// iblis: differs named by what it holds here

// A text made from characters.
struct Made_@ : Ref_@
{
    __forceinline Made_@(const char* szText) { sub_00000001407E4900(this, szText); }
};
struct Text_@ : Ref_@
{
    Ref_@ sub_00000001407E5EB0(char cFrom, char cTo) const;   // 0x00000001407E5EB0
    Ref_@ sub_00000001407E32A0() const;
};
@D@
// The name of a package's index, with its blanks replaced.
// 0x00000001407E32A0
Ref_@ Text_@::sub_00000001407E32A0() const
{
    return static_cast<const Text_@&>(@E@).sub_00000001407E5EB0(' ', '_');
}
'''
    APP='''    if (HasText_@(b.Name()))
    {
        unsigned int nLength = b.Name()->nLength & 0x3FFFFFFF;
        const char* pText = b.Name()->aText;
        if (b.Name()->nLength < 0)
            pText = *(const char* const*)pText;
        t.sub_00000001407E5090(pText, nLength);
    }
'''
    D='''// One path below another.
struct Joined_@ : Ref_@
{
    __forceinline Joined_@(const Ref_@& a, const Ref_@& b) : Ref_@(a)
    {
'''+APP.replace('t.sub','sub').replace('\n    ','\n        ').replace('    if (Has','        if (Has',1)+'''    }
};
'''
    for bh,std,k in itertools.product((0,1),(True,False),(0,1)):
        E=['Joined_@(Ref_@((Ref_@&&)*sub_00000001407E4900((Ref_@*)&tRaw, "_pksi_")), *this)','Joined_@(Ref_@(Made_@("_pksi_")), *this)'][k]
        yield '%d%d%d'%(bh,std,k),(base(V,bh,std)+T.replace('@D@',D).replace('@E@',E)).replace('@',V)
