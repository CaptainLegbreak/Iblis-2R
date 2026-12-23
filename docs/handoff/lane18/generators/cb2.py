from atom import w,W
import re
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
for v,vt in (('1410F8460','14178E370'),('141123690','1417BD8A0')):
    s=open(f'{W}{v}/c0.cpp').read()
    i=s.index('extern void* g_0000000'+vt); j=s.index('// blz::function')
    s=s[:i]+f'''// The held callable; one class for each message, with equal virtual tables.   0x0000000{vt}
template <int nMessage>
struct Impl_{v} : FunctionImplBase
{{
    Bound_{v} tBound;                 // 0x08

    Impl_{v}(Bound_{v}&& t) : tBound(static_cast<Bound_{v}&&>(t)) {{}}
    virtual void Destroy(int nFlags);
    virtual void Invoke();
    virtual void GetInfo(void* pInfo) const;
    virtual void MoveTo(void* pWhere);
    virtual void CopyTo(void* pWhere) const;
}};

'''+s[j:]
    s=rep(s,'''    virtual void Invoke();
};''','''    virtual void Invoke();
    virtual void GetInfo(void* pInfo) const;
    virtual void MoveTo(void* pWhere);
    virtual void CopyTo(void* pWhere) const;
};''')
    s=rep(s,f'''    Function_{v}(void** pVtbl, void (*pfnHandler)(), Owner_{v}* pOwner)
    {{
        ::new (this) Impl_{v}(pVtbl, ''',f'''    template <int nMessage>
    Function_{v}(Impl_{v}<nMessage>*, void (*pfnHandler)(), Owner_{v}* pOwner)
    {{
        ::new (this) Impl_{v}<nMessage>(''')
    for k in (1,2): s=s.replace(f'(g_0000000{vt}, ',f'((Impl_{v}<{k}>*)nullptr, ',1)
    w(v,'c1',s)
for v,vt in (('1410F8460','14178E370'),('141123690','1417BD8A0')):
    s=open(f'{W}{v}/c1.cpp').read()
    t=rep(s,f'''// The held callable; one class''',f'''// The part of a held callable that doesn't depend on the message: the bound call itself.
struct Holder_{v} : FunctionImplBase
{{
    Bound_{v} tBound;                 // 0x08

    Holder_{v}(Bound_{v}&& t) : tBound(static_cast<Bound_{v}&&>(t)) {{}}
}};

// The held callable; one class''')
    t=rep(t,f'''struct Impl_{v} : FunctionImplBase
{{
    Bound_{v} tBound;                 // 0x08

    Impl_{v}(Bound_{v}&& t) : tBound(''',f'''struct Impl_{v} : Holder_{v}
{{
    Impl_{v}(Bound_{v}&& t) : Holder_{v}(''')
    w(v,'c2',t)
for v,x in (('1410F8460','140C2FED0'),('141123690','1410F5400')):
    s=open(f'{W}{v}/c2.cpp').read(); i=s.index('struct Impl_'); a,b=s[:i],s[i:]
    for l,m in (('virtual void Destroy(int nFlags);','14005F380'),('virtual void Invoke();','140C2FF00'),('virtual void GetInfo(void* pInfo) const;','1400DD500'),('virtual void MoveTo(void* pWhere);',x),('virtual void CopyTo(void* pWhere) const;',x)):
        b=b.replace(l,l+f'   // 0x0000000{m}',1)
    w(v,'c3',a+b)
