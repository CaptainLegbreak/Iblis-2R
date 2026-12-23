# vt2.py: std::vector<T>::emplace_back sources (engine allocator). gen(...) returns the Vector struct with EmplaceBack.
import subprocess,sys,re,os
HEAD='''typedef unsigned long long U64;
struct IAllocator_14053D7B0 { virtual void Slot0(); virtual void* Allocate(U64 nSize, U64 nAlign); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* p); };
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
[[noreturn]] void sub_00000001401B4B70();   // 0x00000001401B4B70
// iblis: differs its body only calls the [[noreturn]] _Xlength_error; declaring it noreturn keeps the original cold-path layout
'''
def gen(V,T,al,par='const {T}& tValue',arg='tValue',move='memcpy',pub=None,ret=True,ctor=None,methods='',refs=True):
    """move: memcpy | loop | (copyrange call, moverange call) templates with {a},{b},{d}; pub: template with {new},{n},{c}"""
    par=par.format(T=T); ctor=ctor or '*{at} = '+arg+';'
    if move=='memcpy': cr=mr='memcpy({d}, {a}, (char*){b} - (char*){a});'
    elif move=='loop': cr=mr='UninitializedMove({a}, {b}, {d});'
    else: cr,mr=move
    R=f'{T}&' if ret else 'void'
    f,l,e=('rFirst','rLast','rEnd') if refs else ('pFirst','pLast','pEnd')
    rf=f'''        {T}*& rFirst = pFirst;
        {T}*& rLast = pLast;
        {T}*& rEnd = pEnd;
''' if refs else ''
    P=pub.format(new='pNew',n='nNewSize',c='nNewCapacity')+'\n' if pub else f'''{T}* pOld = {f};
        if (pOld)
            sub_00000001406DC3E0()->Free(pOld);
        {f} = pNew;
        {l} = pNew + nNewSize;
        {e} = pNew + nNewCapacity;
'''
    lp=f'''    static __forceinline void UninitializedMove({T}* pFrom, {T}* pTo, {T}* pDest)
    {{
        for (; pFrom != pTo; ++pFrom, ++pDest)
            new ((void*)pDest) {T}(*pFrom);
    }}
''' if move=='loop' else ''
    return f'''struct {V}
{{
    {T}* pFirst;    // 0x00
    {T}* pLast;     // 0x08
    {T}* pEnd;      // 0x10

{methods}{lp}    __forceinline {R} EmplaceBack({par})
    {{
        {T}* pWhere = pLast;
        if (pWhere != pEnd)
        {{
            {ctor.format(at='pWhere')}
            {'return *pLast++;' if ret else '++pLast;'}
{'' if ret else '            return;'+chr(10)}        }}
{rf}        const U64 nWhereOff = pWhere - {f};
        const U64 nOldSize = {l} - {f};
        const U64 nMax = 0xFFFFFFFF;
        if (nOldSize == nMax)
            sub_00000001401B4B70();
        const U64 nNewSize = nOldSize + 1;
        const U64 nOldCapacity = {e} - {f};
        U64 nNewCapacity = nMax;
        if (nOldCapacity <= nMax - nOldCapacity / 2)
        {{
            nNewCapacity = nOldCapacity + nOldCapacity / 2;
            if (nNewCapacity < nNewSize)
                nNewCapacity = nNewSize;
        }}
        IAllocator_14053D7B0* pAllocator = sub_00000001406DC3E0();
        auto pfnAllocate = (*(void* (***)(IAllocator_14053D7B0*, U64, U64))pAllocator)[1];
        {T}* const pNew = ({T}*)pfnAllocate(pAllocator, nNewCapacity * sizeof({T}), {al});
        {T}* const pConstructed = pNew + nWhereOff;
        {ctor.format(at='pConstructed')}
        if (pWhere == {l})
        {{
            {cr.format(a=f,b=l,d='pNew')}
        }}
        else
        {{
            {mr.format(a=f,b='pWhere',d='pNew')}
            {mr.format(a='pWhere',b=l,d='pConstructed + 1')}
        }}
        {P}{'        return *pConstructed;'+chr(10) if ret else ''}    }}
}};
'''
def put(v,t):
    os.makedirs('/home/claude/iblis-2r/work/'+v,exist_ok=True); open('/home/claude/iblis-2r/work/'+v+'/candidate.cpp','w').write(t)
    o=subprocess.run(['mm',v],capture_output=True,text=True).stdout.split('\n')
    print('\n'.join(x[:230] for x in o[1:4] if 'bodies not' not in x)); return o

def split(t,T):
    """turn EmplaceBack into the library's shape: with-unused-capacity, reallocate(where, value)"""
    m=re.search(r'    __forceinline (\S+&?|void) EmplaceBack\((.*?)\)\n    \{\n        %s\* pWhere = pLast;\n        if \(pWhere != pEnd\)\n        \{\n            (.*?)\n            (return \*pLast\+\+;|\+\+pLast;)\n(            return;\n)?        \}\n'%re.escape(T),t,re.S)
    R,par,ct,_,_2=m.groups(); names=', '.join(re.findall(r'(\w+)(?:,|$)',par))
    un=f'''    __forceinline {T}& EmplaceUnused({par})
    {{
        {ct.replace('pWhere','pLast')}
        {T}& rNew = *pLast;
        ++pLast;
        return rNew;
    }}
    __forceinline {T}& EmplaceBack({par})
    {{
        if (pLast != pEnd)
            return EmplaceUnused({names});
        return *EmplaceReallocate(pLast{', '+names if names else ''});
    }}
    __forceinline {T}* EmplaceReallocate({T}* const pWhere{', '+par if par else ''})
    {{
'''
    t=t[:m.start()]+un+t[m.end():]
    if 'return *pConstructed;' in t: return t.replace('return *pConstructed;','return pConstructed;')
    i=t.index('EmplaceReallocate('+T+'* const'); j=t.index('\n    }\n',i); return t[:j]+'\n        return pConstructed;'+t[j:]
