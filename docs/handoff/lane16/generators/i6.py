import itertools,sys; sys.path.insert(0,'/root/s/tx'); import i4,i5
NEWD=i5.NEWD; OLDD=i5.OLDD
def fb():
    V='140FB57F0'
    for k,s in i4.fb():
        if k[1]=='0': continue
        s=i5.two(s,V)
        # base with the reading-twice destructor, derived result type with the other
        E='''// A reference that is given up at the end of the statement.
struct Empty_140FB57F0
{
    Ref_140FB57F0 t;
'''
        A='''    __forceinline Ref_140FB57F0& operator=(Ref_140FB57F0&& t)
    {
        Shared_0000000140614050* pOld = p;
        p = t.p;
        t.p = pOld;
        t.Set(nullptr);
        return *this;
    }
'''
        assert A in s
        for i,(a,b) in enumerate(((A+'''    __forceinline void Reset()
    {
        Ref_140FB57F0 t;
        Shared_0000000140614050* pOld = p;
        p = t.p;
        t.p = pOld;
        t.Set(nullptr);
    }
''','pOwner->tLoaded.Reset();'),(A+'''    __forceinline void Reset()
    {
        SharedRef_0000000140614050 t;
        t.pShared = p;
        p = nullptr;
        sub_000000014061D0E0(&t, nullptr);
        if (t.pShared && t.pShared->Drop())
            t.pShared->Delete();
    }
''','pOwner->tLoaded.Reset();'))):
            t=s.replace(A,a).replace('pOwner->tLoaded = Ref_140FB57F0();',b)
            yield k+'%d'%i,t
            if i==0: yield k+'%dn'%i,t.replace(OLDD,NEWD)
def e3():
    V='1407E32A0'
    for k,s in i5.e3():
        s=s.replace('static_cast<const Text_1407E32A0&>(Joined_1407E32A0(Ref','reinterpret_cast<const Text_1407E32A0&>((const Ref_1407E32A0&)Joined_1407E32A0(Ref')
        yield k,s
        # the joined text read twice, the others once
        if 'all' in k: 
            t=s.replace(NEWD,OLDD).replace('struct Joined_1407E32A0 : Ref_1407E32A0\n{\n','struct Joined_1407E32A0\n{\n    Ref_1407E32A0 t;\n')
