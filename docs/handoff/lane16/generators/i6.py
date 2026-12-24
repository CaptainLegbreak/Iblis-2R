import itertools,sys; sys.path.insert(0,'/root/s/tx'); import i4,i5
NEWD=i5.NEWD; OLDD=i5.OLDD
def fb():
    V='140F314C0'
    for k,s in i4.fb():
        if k[1]=='0': continue
        s=i5.two(s,V)
        # base with the reading-twice destructor, derived result type with the other
        E='''// A reference that is given up at the end of the statement.
struct Empty_140F314C0
{
    Ref_140F314C0 t;
'''
        A='''    __forceinline Ref_140F314C0& operator=(Ref_140F314C0&& t)
    {
        Shared_00000001405A5060* pOld = p;
        p = t.p;
        t.p = pOld;
        t.Set(nullptr);
        return *this;
    }
'''
        assert A in s
        for i,(a,b) in enumerate(((A+'''    __forceinline void Reset()
    {
        Ref_140F314C0 t;
        Shared_00000001405A5060* pOld = p;
        p = t.p;
        t.p = pOld;
        t.Set(nullptr);
    }
''','pOwner->tLoaded.Reset();'),(A+'''    __forceinline void Reset()
    {
        SharedRef_00000001405A5060 t;
        t.pShared = p;
        p = nullptr;
        sub_00000001405AD780(&t, nullptr);
        if (t.pShared && t.pShared->Drop())
            t.pShared->Delete();
    }
''','pOwner->tLoaded.Reset();'))):
            t=s.replace(A,a).replace('pOwner->tLoaded = Ref_140F314C0();',b)
            yield k+'%d'%i,t
            if i==0: yield k+'%dn'%i,t.replace(OLDD,NEWD)
def e3():
    V='140772180'
    for k,s in i5.e3():
        s=s.replace('static_cast<const Text_140772180&>(Joined_140772180(Ref','reinterpret_cast<const Text_140772180&>((const Ref_140772180&)Joined_140772180(Ref')
        yield k,s
        # the joined text read twice, the others once
        if 'all' in k: 
            t=s.replace(NEWD,OLDD).replace('struct Joined_140772180 : Ref_140772180\n{\n','struct Joined_140772180\n{\n    Ref_140772180 t;\n')
