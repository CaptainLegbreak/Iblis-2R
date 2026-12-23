import os
exec(open('/home/claude/v/rx.py').read().replace("__name__=='__main__'","0"))
v=os.environ['VA']
b=gen(v); M=f'Matcher_{v}'; RC=f'RefCount_{v}'
i=b.index(f'    __forceinline {M}& operator=('); j=b.index('};\n',i)
lp=b.index('    {\n        '+M+' tNew'); le=b.index('    }\n',lp)+6
call=re.search(r'tNew = (sub_\w+\(pRules\));',b)[1]
ops={
'load2':f'''    __forceinline {M}& operator=({M}&& t)
    {{
        void* pNewObject = t.pObject;
        {RC}* pNewCount = t.pRefCount;
        pObject = pNewObject;
        {RC}* pOld = pRefCount;
        pRefCount = pNewCount;
        t.pObject = nullptr;
        t.pRefCount = nullptr;
        Release(pOld);
        return *this;
    }}
''',
'swap':f'''    __forceinline {M}& operator=({M}&& t)
    {{
        {M} tOld(static_cast<{M}&&>(t));
        tOld.Swap(*this);
        return *this;
    }}
    __forceinline void Swap({M}& t)
    {{
        void* pOldObject = t.pObject;
        t.pObject = pObject;
        pObject = pOldObject;
        {RC}* pOldCount = t.pRefCount;
        t.pRefCount = pRefCount;
        pRefCount = pOldCount;
    }}
''',
'byval':f'''    __forceinline {M}& operator=({M} t)
    {{
        void* pOldObject = t.pObject;
        t.pObject = pObject;
        pObject = pOldObject;
        {RC}* pOldCount = t.pRefCount;
        t.pRefCount = pRefCount;
        pRefCount = pOldCount;
        return *this;
    }}
'''}
mv=f'    __forceinline {M}({M}&& t) : pObject(t.pObject), pRefCount(t.pRefCount) {{ t.pObject = nullptr; t.pRefCount = nullptr; }}\n'
lps={'named':f'    {{\n        {M} tNew = {call};\n        *pOut = static_cast<{M}&&>(tNew);\n    }}\n','temp':f'        *pOut = {call};\n'}
TEXTS=[];LAB=[]
for ol,o in ops.items():
    for ll,l in lps.items():
        for dl in ('dtor','nodtor'):
            x=b[:i]+o+b[j:lp]+l+b[le:]
            x=x.replace(f'    {M}({M}&& t);\n',mv)
            if dl=='nodtor':
                if ol!='load2': continue
                x=x.replace(f'    __forceinline ~{M}() {{ Release(pRefCount); }}\n','')
            TEXTS.append(x);LAB.append(ol+' '+ll+' '+dl)
B0=TEXTS[LAB.index('load2 named nodtor')].replace('++pRules, ++pOut','++pOut, ++pRules')
A0=ops['load2']
TEXTS=[B0];LAB=['base']
def V(l,o,mvx=None):
    x=B0.replace(A0,o); 
    TEXTS.append(x);LAB.append(l)
sw=ops['swap']
V('swap',sw.replace(f'{M} tOld(static_cast<{M}&&>(t));',f'{M} tOld(static_cast<{M}&&>(t));').replace('        return *this;','        Release(tOld.pRefCount);\n        return *this;'))
V('zero1',A0.replace('''        pObject = pNewObject;
''','').replace('''        t.pObject = nullptr;
        t.pRefCount = nullptr;
''','').replace(f'        {RC}* pOld = pRefCount;\n','''        t.pObject = nullptr;
        t.pRefCount = nullptr;
        pObject = pNewObject;
'''+f'        {RC}* pOld = pRefCount;\n'))
V('zero2',A0.replace('''        t.pObject = nullptr;
        t.pRefCount = nullptr;
''','').replace('        pRefCount = pNewCount;\n','''        t.pObject = nullptr;
        t.pRefCount = nullptr;
        pRefCount = pNewCount;
'''))
V('oldfirst',A0.replace(f'        {RC}* pOld = pRefCount;\n','').replace('        void* pNew',f'        {RC}* pOld = pRefCount;\n        void* pNew'))
x=B0.replace(f'        {M} tNew = {call};\n        *pOut = static_cast<{M}&&>(tNew);\n',f'        {M} tNew = {call};\n        {M} tMoved(static_cast<{M}&&>(tNew));\n        *pOut = static_cast<{M}&&>(tMoved);\n')
TEXTS.append(x);LAB.append('twomoves')
x=B0.replace(f'        {M} tNew = {call};\n        *pOut = static_cast<{M}&&>(tNew);\n',f'        {M} tNew = {call};\n        pOut->Take(tNew.pObject, tNew.pRefCount);\n        tNew.pObject = nullptr;\n        tNew.pRefCount = nullptr;\n').replace(A0,A0+f'    __forceinline void Take(void* pNewObject, {RC}* pNewCount)\n    {{\n        pObject = pNewObject;\n        {RC}* pOld = pRefCount;\n        pRefCount = pNewCount;\n        Release(pOld);\n    }}\n')
TEXTS.append(x);LAB.append('take')
import itertools
st={'A':'void* pNewObject = t.pObject;','B':f'{RC}* pNewCount = t.pRefCount;','C':'pObject = pNewObject;','D':f'{RC}* pOld = pRefCount;','E':'pRefCount = pNewCount;','F':'t.pObject = nullptr;','G':'t.pRefCount = nullptr;'}
TEXTS=[];LAB=[]
for p in itertools.permutations('ABCDEFG'):
    ix={c:k for k,c in enumerate(p)}
    if not(ix['A']<ix['C'] and ix['B']<ix['E'] and ix['D']<ix['E'] and ix['A']<ix['F'] and ix['B']<ix['G'] and ix['F']<ix['G']): continue
    o=f'    __forceinline {M}& operator=({M}&& t)\n    {{\n'+''.join('        '+st[c]+'\n' for c in p)+'        Release(pOld);\n        return *this;\n    }\n'
    TEXTS.append(B0.replace(A0,o)); LAB.append(''.join(p))
print(len(TEXTS))
TEXTS=[];LAB=[]
def V2(l,body): TEXTS.append(B0.replace(A0,f'    __forceinline {M}& operator=({M}&& t)\n    {{\n'+body+'        return *this;\n    }\n')); LAB.append(l)
mvt=f'        {M} tMoved(static_cast<{M}&&>(t));\n'
V2('xchg',mvt+f'        pObject = Exchange(tMoved.pObject, pObject);\n        tMoved.pRefCount = Exchange(pRefCount, tMoved.pRefCount);\n        Release(tMoved.pRefCount);\n')
V2('sw1',mvt+f'        void* pA = pObject;\n        pObject = tMoved.pObject;\n        tMoved.pObject = pA;\n        {RC}* pB = pRefCount;\n        pRefCount = tMoved.pRefCount;\n        tMoved.pRefCount = pB;\n        Release(tMoved.pRefCount);\n')
V2('sw2',mvt+f'        SwapValues(pObject, tMoved.pObject);\n        SwapValues(pRefCount, tMoved.pRefCount);\n        Release(tMoved.pRefCount);\n')
V2('sw2r',mvt+f'        SwapValues(tMoved.pObject, pObject);\n        SwapValues(tMoved.pRefCount, pRefCount);\n        Release(tMoved.pRefCount);\n')
V2('sw3',f'        void* pA = nullptr;\n        {RC}* pB = nullptr;\n        SwapValues(pA, t.pObject);\n        SwapValues(pB, t.pRefCount);\n        SwapValues(pObject, pA);\n        SwapValues(pRefCount, pB);\n        Release(pB);\n')
V2('sw4',f'        {M} tMoved;\n        SwapValues(tMoved.pObject, t.pObject);\n        SwapValues(tMoved.pRefCount, t.pRefCount);\n        SwapValues(pObject, tMoved.pObject);\n        SwapValues(pRefCount, tMoved.pRefCount);\n        Release(tMoved.pRefCount);\n')
V2('nullsw',f'        pObject = Exchange(t.pObject, nullptr);\n        Release(Exchange(pRefCount, Exchange(t.pRefCount, nullptr)));\n')
V2('nullsw2',f'        void* pA = Exchange(t.pObject, nullptr);\n        {RC}* pB = Exchange(t.pRefCount, nullptr);\n        pObject = pA;\n        Release(Exchange(pRefCount, pB));\n')
V2('assignstruct',f'        const Parts tParts = {{ t.pObject, t.pRefCount }};\n        t.pObject = nullptr;\n        t.pRefCount = nullptr;\n        pObject = tParts.pObject;\n        {RC}* pOld = pRefCount;\n        pRefCount = tParts.pRefCount;\n        Release(pOld);\n')
V2('mvpar',f'        Reset(t.pObject, t.pRefCount, t);\n')
H2='''template <typename T, typename U>
__forceinline T Exchange(T& t, U tNew) { T tOld = t; t = static_cast<T>(tNew); return tOld; }
template <typename T>
__forceinline void SwapValues(T& a, T& b) { T t = static_cast<T&&>(a); a = static_cast<T&&>(b); b = static_cast<T&&>(t); }
'''
for k in range(len(TEXTS)):
    x=TEXTS[k].replace(f'// A shared pointer to',H2+'// A shared pointer to')
    x=x.replace(f'    {M}() : pObj',f'    struct Parts {{ void* pObject; {RC}* pRefCount; }};\n    __forceinline void Reset(void* pA, {RC}* pB, {M}& t)\n    {{\n        t.pObject = nullptr;\n        t.pRefCount = nullptr;\n        pObject = pA;\n        {RC}* pOld = pRefCount;\n        pRefCount = pB;\n        Release(pOld);\n    }}\n    {M}() : pObj')
    TEXTS[k]=x
z1=[t for t in [B0]][0]
oZ=f'    __forceinline {M}& operator=({M}&& t)\n    {{\n'+''.join('        '+st[c]+'\n' for c in 'ABFGCDE')+'        Release(pOld);\n        return *this;\n    }\n'
Z=B0.replace(A0,oZ)
i=Z.index(f'    {M}* pOut = aMatchers.pData;'); j=Z.index(f'    {{\n        MatcherArray_{v} aCopy')
SR=re.search(r'pRules = (\S+)\.pData',Z)[1]; R_=f'Rules_{v}'
asg=f'*%s = static_cast<{M}&&>(tNew);'
L={}
L['idx']=f'''    for (unsigned long long i = 0; i < {SR}.nCount; ++i)
    {{
        {M} tNew = {call.replace('pRules','&'+SR+'.pData[i]')};
        aMatchers.pData[i] = static_cast<{M}&&>(tNew);
    }}
'''
L['transform']=f'''    Transform({SR}.pData, {SR}.pData + {SR}.nCount, aMatchers.pData, [](const {R_}& r) {{ return {call.replace('pRules','&r')}; }});
'''
L['transform2']=L['transform'].replace('Transform(','Transform2(')
L['transform3']=L['transform'].replace('Transform(','Transform3(')
L['fn']=L['transform'].replace('[](const '+R_+'& r) { return '+call.replace('pRules','&r')+'; }','&'+call[:call.index('(')]).replace('Transform(','TransformP(')
L['while']=f'''    {M}* pOut = aMatchers.pData;
    const {R_}* pRules = {SR}.pData;
    const {R_}* pEnd = {SR}.pData + {SR}.nCount;
    while (pRules != pEnd)
    {{
        {M} tNew = {call};
        *pOut++ = static_cast<{M}&&>(tNew);
        ++pRules;
    }}
'''
L['ref']=f'''    {M}* pOut = aMatchers.pData;
    for (const {R_}* pRules = {SR}.pData, *pEnd = {SR}.pData + {SR}.nCount; pRules != pEnd; ++pOut, ++pRules)
        pOut->Set({call});
'''
TH='''template <typename I, typename O, typename F>
__forceinline O Transform(I p, I pEnd, O pOut, F fn)
{
    for (; p != pEnd; ++p, ++pOut) { auto tNew = fn(*p); *pOut = static_cast<decltype(tNew)&&>(tNew); }
    return pOut;
}
template <typename I, typename O, typename F>
__forceinline O Transform2(I p, I pEnd, O pOut, F fn)
{
    for (; p != pEnd; ++p, ++pOut) *pOut = fn(*p);
    return pOut;
}
template <typename I, typename O, typename F>
__forceinline O Transform3(I p, I pEnd, O pOut, F fn)
{
    for (; p != pEnd; ++pOut, ++p) *pOut = fn(*p);
    return pOut;
}
template <typename I, typename O, typename F>
__forceinline O TransformP(I p, I pEnd, O pOut, F fn)
{
    for (; p != pEnd; ++pOut, ++p) *pOut = fn(p);
    return pOut;
}
'''
TEXTS=[Z];LAB=['Z']
for l,b_ in L.items():
    x=Z[:i]+b_+Z[j:]
    x=x.replace(f'extern NameCheck_{v} g_',TH+f'extern NameCheck_{v} g_') if 'Transf' in b_ else x
    if l=='ref': x=x.replace(oZ,oZ+f'    __forceinline void Set({M} t) {{ *this = static_cast<{M}&&>(t); }}\n')
    TEXTS.append(x);LAB.append(l)
T3=TEXTS[LAB.index('transform3')]
TEXTS=[];LAB=[]
A_=lambda l,x:(TEXTS.append(x),LAB.append(l))
dec=lambda x:x.replace('_InterlockedExchangeAdd(&pCount->nUses, -1) == 1','_InterlockedDecrement(&pCount->nUses) == 0').replace('_InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1','_InterlockedDecrement(&pCount->nWeaks) == 0').replace('extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);\n#pragma intrinsic(_InterlockedExchangeAdd)','extern "C" long _InterlockedDecrement(long volatile* pValue);\n#pragma intrinsic(_InterlockedDecrement)')
A_('dec',dec(T3))
memb=lambda x:x.replace(f'''            pCount->Destroy();
            if (_InterlockedDecrement(&pCount->nWeaks) == 0)
                pCount->DeleteThis();
''','            pCount->Destroy();\n            pCount->ReleaseWeak();\n').replace('    virtual void DeleteThis();\n','    virtual void DeleteThis();\n    void ReleaseWeak() { if (_InterlockedDecrement(&nWeaks) == 0) DeleteThis(); }\n')
A_('decmemb',memb(dec(T3)))
# real shared_ptr
a=T3.index(f'struct {RC}\n'); c=T3.index(f'{M} sub_',a)
real=T3[:a]+f'typedef std::shared_ptr<void> {M};\n'+T3[c:]
real=real.replace('#include <new>\n','#include <new>\n#include <memory>\n').replace('extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0\n','extern "C" void* memcpy(void* pDest, const void* pSrc, size_t nSize);   // 0x00000001415714E0\n')
A_('real',real)
A_('real17','// iblis: std:c++17\n'+real)
A_('realauto',real.replace(' auto tNew = fn(*p); *pOut = static_cast<decltype(tNew)&&>(tNew);',' *pOut = fn(*p);'))
TEXTS=[];LAB=[]
fn=call[:call.index('(')]
D0=re.search(r'%s %s\(const %s\* pRules\);[^\n]*\n'%(M,fn,R_),T3)[0]
FK=f'''void* Ext1(const {R_}* p);
{RC}* Ext2(const {R_}* p);
static __declspec(noinline) {M} {fn}(const {R_}* pRules)
{{
    {M} t;
    t.pObject = Ext1(pRules);
    t.pRefCount = Ext2(pRules);
    return t;
}}
'''
dt=f'    __forceinline ~{M}() {{ Release(pRefCount); }}\n'
a=B0
for l,x in (('T3',T3),('dec',dec(T3))):
    y=x.replace(D0,FK)
    A_(l+' fake nodtor',y)
    A_(l+' fake dtor',y.replace(f'    {M}() : pObj',dt+f'    {M}() : pObj'))
    A_(l+' fake dtor direct',y.replace(f'    {M}() : pObj',dt+f'    {M}() : pObj').replace(' auto tNew = fn(*p); *pOut = static_cast<decltype(tNew)&&>(tNew);',' *pOut = fn(*p);').replace('*pOut = fn(*p);\n    return','*pOut = fn(*p);\n    return'))
base=[t for t,l in zip(TEXTS,LAB) if l=='T3 fake dtor direct'][0]
TEXTS=[];LAB=[]
def V3(l,body,extra=''): TEXTS.append(base.replace(oZ,f'    __forceinline {M}& operator=({M}&& t)\n    {{\n'+body+'        return *this;\n    }\n'+extra).replace('// A shared pointer to',H2+'// A shared pointer to',1)); LAB.append(l)
assert oZ in base
tm=f'        {M} tMoved(static_cast<{M}&&>(t));\n'
V3('move swap',tm+'        SwapValues(tMoved.pObject, pObject);\n        SwapValues(tMoved.pRefCount, pRefCount);\n')
V3('move swap2',tm+'        SwapValues(pObject, tMoved.pObject);\n        SwapValues(pRefCount, tMoved.pRefCount);\n')
V3('move swapcount',tm+'        SwapValues(tMoved.pRefCount, pRefCount);\n        SwapValues(tMoved.pObject, pObject);\n')
V3('swapself',f'        SwapValues(t.pObject, pObject);\n        SwapValues(t.pRefCount, pRefCount);\n')
V3('ifself',f'        if (this != &t)\n        {{\n            pObject = t.pObject;\n            {RC}* pNewCount = t.pRefCount;\n            t.pObject = nullptr;\n            t.pRefCount = nullptr;\n            Release(pRefCount);\n            pRefCount = pNewCount;\n        }}\n')
V3('Aobj',f'        pObject = t.pObject;\n        {RC}* pOld = pRefCount;\n        pRefCount = t.pRefCount;\n        t.pObject = nullptr;\n        t.pRefCount = nullptr;\n        Release(pOld);\n')
V3('Bobj',f'        pObject = t.pObject;\n        {M} tOld;\n        tOld.pRefCount = pRefCount;\n        pRefCount = t.pRefCount;\n        t.pObject = nullptr;\n        t.pRefCount = nullptr;\n')
V3('Cobj',f'        {M} tOld;\n        tOld.pRefCount = pRefCount;\n        tOld.pObject = pObject;\n        pObject = t.pObject;\n        pRefCount = t.pRefCount;\n        t.pObject = nullptr;\n        t.pRefCount = nullptr;\n')
rr=real.replace(D0,'').replace(f'{M} {fn}(',f'{M} {fn}(')
rb=f'''extern void* Ext1(const {R_}* p);
void Ext3(void* p);
static __declspec(noinline) {M} {fn}(const {R_}* pRules)
{{
    return {M}(Ext1(pRules), Ext3);
}}
'''
i_=real.index(f'{M} {fn}(const'); k_=real.index('\n',i_)+1
rr=real[:i_]+rb+real[k_:]
TEXTS.append(rr);LAB.append('realbody')
TEXTS.append(rr.replace(' auto tNew = fn(*p); *pOut = static_cast<decltype(tNew)&&>(tNew);',' *pOut = fn(*p);'));LAB.append('realbody direct')
