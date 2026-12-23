import itertools
exec(open('/home/claude/v/sp3.py').read().replace("for (v,al),t in S.items()","for (v,al),t in ()"))
b=S[('1406DB100',16)]
b=b.replace('#include <new>\n','#include <new>\n#include <emmintrin.h>\n')
b=b.replace('    void* aSlots[12];                           // 0x00\n','    Pair_1406DB100 aSlots[3];                   // 0x00\n').replace('struct Table_1406DB100\n','struct Pair_1406DB100\n{\n    __m128i a;                                  // 0x00\n    __m128i b;                                  // 0x10\n\n    Pair_1406DB100() : a(_mm_setzero_si128()), b(_mm_setzero_si128()) {}\n};\n\nstruct Table_1406DB100\n',1).replace('aSlots(), nMask','nMask')
TEXTS=[];LAB=[]
def A(l,x): TEXTS.append(x);LAB.append(l)
A('pair',b)
lst='''    List_1406DB100()
        : pFirst(nullptr), pLast(nullptr), pEnd(nullptr)
    {
    }
'''
assert lst in b
A('list body',b.replace(lst,'    List_1406DB100() : pFirst(nullptr)\n    {\n        pLast = nullptr;\n        pEnd = nullptr;\n    }\n'))
A('list m128',b.replace(lst,'    List_1406DB100() : pFirst(nullptr) { _mm_storeu_si128(reinterpret_cast<__m128i*>(&pLast), _mm_setzero_si128()); }\n'))
A('cnt body',b.replace(', nCount(0), nUnknown80(0)\n    {\n',')\n    {\n        nCount = 0;\n        nUnknown80 = 0;\n'.replace(')\n','\n',1)))
A('list none',b.replace(lst,'    List_1406DB100() : pFirst(), pLast(), pEnd() {}\n'))
A('list tail',b.replace('    void* pLast;                                // 0x08\n    void* pEnd;                                 // 0x10\n','    struct Rest { void* pLast; void* pEnd; Rest() : pLast(nullptr), pEnd(nullptr) {} } tRest;\n').replace(lst,'    List_1406DB100() : pFirst(nullptr) {}\n'))
A('list3',b.replace(lst,'    List_1406DB100() : pFirst(nullptr), pLast(nullptr), pEnd(nullptr) {}\n').replace('unsigned long long nUnknown80;              // 0x80','void* pUnknown80;                           // 0x80').replace('nUnknown80(0)','pUnknown80(nullptr)'))
A('m128 long',b.replace(lst,'    List_1406DB100() : pFirst(nullptr) { _mm_store_si128(reinterpret_cast<__m128i*>(&pLast), _mm_setzero_si128()); }\n'))
Bz={'castps':'_mm_castps_si128(_mm_setzero_ps())','brace':'__m128i()','set1':'_mm_set1_epi32(0)','set64':'_mm_set_epi64x(0, 0)','xor':'_mm_xor_si128(a, a)','load0':'_mm_cvtsi32_si128(0)','same':'a'}
base=dict(zip(LAB,TEXTS)); TEXTS=[];LAB=[]
for l in ('list none','list m128'):
    for k,z in Bz.items(): A(l+' '+k,base[l].replace('b(_mm_setzero_si128())',f'b({z})'))
    A(l+' body',base[l].replace(', b(_mm_setzero_si128()) {}',' { b = _mm_setzero_si128(); }'))
    A(l+' floatb',base[l].replace('    __m128i b;  ','    __m128 b;  ').replace('b(_mm_setzero_si128())','b(_mm_setzero_ps())'))
    A(l+' floata',base[l].replace('    __m128i a;  ','    __m128 a;  ').replace('a(_mm_setzero_si128())','a(_mm_setzero_ps())'))
    A(l+' doubleb',base[l].replace('    __m128i b;  ','    __m128d b;  ').replace('b(_mm_setzero_si128())','b(_mm_setzero_pd())'))
c=dict(zip(LAB,TEXTS))['list none castps']; base2=b
TEXTS=[];LAB=[]
LN='    List_1406DB100() : pFirst(), pLast(), pEnd() {}\n'
assert LN in c
f={'n':'pFirst(nullptr)','v':'pFirst()'}
forms={'nnn':'    List_1406DB100() : pFirst(nullptr), pLast(nullptr), pEnd(nullptr) {}\n',
'chain':'    List_1406DB100() { pFirst = pLast = pEnd = nullptr; }\n','chain2':'    List_1406DB100() { pEnd = pLast = pFirst = nullptr; }\n',
'body':'    List_1406DB100() { pFirst = nullptr; pLast = nullptr; pEnd = nullptr; }\n',
'rev':'    List_1406DB100() { pEnd = nullptr; pLast = nullptr; pFirst = nullptr; }\n',
'lef':'    List_1406DB100() { pLast = nullptr; pEnd = nullptr; pFirst = nullptr; }\n',
'elf':'    List_1406DB100() { pFirst = nullptr; pEnd = nullptr; pLast = nullptr; }\n',
'half':'    List_1406DB100() : pFirst(nullptr) { pLast = nullptr; pEnd = nullptr; }\n'}
P0='Pair_1406DB100() : a(_mm_setzero_si128()), b(_mm_castps_si128(_mm_setzero_ps())) {}'
assert P0 in c
pf={'init':P0,'body':'Pair_1406DB100() { a = _mm_setzero_si128(); b = _mm_castps_si128(_mm_setzero_ps()); }','loc':'Pair_1406DB100() { const __m128i tZero = _mm_setzero_si128(); a = tZero; b = _mm_castps_si128(_mm_setzero_ps()); }','rev':'Pair_1406DB100() { b = _mm_castps_si128(_mm_setzero_ps()); a = _mm_setzero_si128(); }','store':'Pair_1406DB100() { _mm_store_si128(&a, _mm_setzero_si128()); _mm_store_ps(reinterpret_cast<float*>(&b), _mm_setzero_ps()); }'}
for k,x in forms.items(): A('L '+k,c.replace(LN,x))
for k,x in pf.items():
    for q in ('nnn','body','half','elf'): A('P '+k+' L '+q,c.replace(P0,x).replace(LN,forms[q]))
A('three',c.replace('    Pair_1406DB100 aSlots[3];                   // 0x00\n','    Pair_1406DB100 tSlot0;                      // 0x00\n    Pair_1406DB100 tSlot1;                      // 0x20\n    Pair_1406DB100 tSlot2;                      // 0x40\n'))
r=dict(zip(LAB,TEXTS))['P rev L nnn']; r1=dict(zip(LAB,TEXTS))['P init L nnn']
TEXTS=[];LAB=[]
for nm,q in (('rev',r),('init',r1)):
    y=q.replace('    unsigned long long nUnknown80;              // 0x80\n','    unsigned long long nUnknown80;              // 0x80\n    void* p88;                                  // 0x88\n').replace('nUnknown80(0)','nUnknown80(0), p88(nullptr)')
    i=y.index('struct List_1406DB100'); j=y.index('};\n',i)+3
    y=y[:i]+'struct List_1406DB100\n{\n    void* pLast;                                // 0x00\n    void* pEnd;                                 // 0x08\n\n    List_1406DB100() : pLast(nullptr), pEnd(nullptr) {}\n};\n'+y[j:]
    A(nm+' 88 in table',y)
    A(nm+' list m',q.replace(forms['nnn'],'    List_1406DB100() : pFirst(nullptr) { _mm_store_si128(reinterpret_cast<__m128i*>(&pLast), _mm_setzero_si128()); }\n'))
    A(nm+' cnt order',q.replace('nCount(0), nUnknown80(0)','nUnknown80(0), nCount(0)').replace('    unsigned long long nCount;                  // 0x78\n    unsigned long long nUnknown80;              // 0x80\n','    unsigned long long nUnknown80;              // 0x78\n    unsigned long long nCount;                  // 0x80\n'))
    A(nm+' regbody',q.replace('        : bHasValue(false)\n    {\n','    {\n        bHasValue = false;\n'))
    A(nm+' tab body',q.replace('        : nMask(0xFFFFF), pFirst(this), pLast(this), nCount(0), nUnknown80(0)\n    {\n','    {\n        nMask = 0xFFFFF;\n        pFirst = this;\n        pLast = this;\n        nCount = 0;\n        nUnknown80 = 0;\n'))
    A(nm+' tab body2',q.replace('        : nMask(0xFFFFF), pFirst(this), pLast(this), nCount(0), nUnknown80(0)\n    {\n','        : nMask(0xFFFFF)\n    {\n        pFirst = this;\n        pLast = this;\n        nCount = 0;\n        nUnknown80 = 0;\n'))
    A(nm+' tab head',q.replace('        : nMask(0xFFFFF), pFirst(this), pLast(this), nCount(0), nUnknown80(0)\n','        : nMask(0xFFFFF), tHead(this)\n').replace('    Table_1406DB100* pFirst;                    // 0x68\n    Table_1406DB100* pLast;                     // 0x70\n    unsigned long long nCount;                  // 0x78\n    unsigned long long nUnknown80;              // 0x80\n','    struct Head { void* pFirst; void* pLast; unsigned long long nCount; unsigned long long nUnknown80; Head(void* p) : pFirst(p), pLast(p), nCount(0), nUnknown80(0) {} } tHead;   // 0x68\n'))
q=base2
i=q.index('struct Pair_1406DB100'); j=q.index('};\n',i)+3
TEXTS=[];LAB=[]
PP='struct Pair_1406DB100\n{\n    void* p00;                                  // 0x00\n    void* p08;                                  // 0x08\n    void* p10;                                  // 0x10\n    void* p18;                                  // 0x18\n\n    Pair_1406DB100() : p00(nullptr), p08(nullptr), p10(nullptr), p18(nullptr) {}\n};\n'
A('four',q[:i]+PP+q[j:])
A('four nnn2',(q[:i]+PP+q[j:]).replace('nCount(0), nUnknown80(0)','nCount(0), pUnknown80(nullptr)').replace('unsigned long long nUnknown80;    ','void* pUnknown80;                 '))
P2=PP.replace('    void* p10;                                  // 0x10\n    void* p18;                                  // 0x18\n','').replace(', p10(nullptr), p18(nullptr)','')
A('two6',(q[:i]+P2+q[j:]).replace('aSlots[3];','aSlots[6];'))
f4=TEXTS[0]
TEXTS=[];LAB=[]
def SW(l,d,i): A(l,f4.replace('    unsigned long long nUnknown80;              // 0x80\n',d).replace(', nUnknown80(0)',i))
SW('double','    double fUnknown80;                          // 0x80\n',', fUnknown80(0.0)')
SW('ints','    unsigned int nUnknown80;                    // 0x80\n    unsigned int nUnknown84;                    // 0x84\n',', nUnknown80(0), nUnknown84(0)')
SW('union','    union { unsigned long long nUnknown80; void* pUnknown80; };   // 0x80\n',', nUnknown80(0)')
SW('sub','    struct Sub { unsigned long long n; Sub() { n = 0; } } tUnknown80;   // 0x80\n','')
SW('arr','    unsigned long long aUnknown80[1];           // 0x80\n',', aUnknown80()')
SW('arr2','    unsigned int aUnknown80[2];                 // 0x80\n',', aUnknown80()')
SW('brace','    struct Sub { unsigned long long n; } tUnknown80;   // 0x80\n',', tUnknown80()')
SW('brace2','    struct Sub { unsigned int a, b; } tUnknown80;   // 0x80\n',', tUnknown80()')
SW('bracecnt','    struct Sub { void* p; } tUnknown80;   // 0x80\n',', tUnknown80{}')
for l,x in list(zip(LAB,TEXTS)): 
    A(l+' cnt',x.replace('    unsigned long long nCount;                  // 0x78\n','    struct Cnt { unsigned long long n; } tCount;   // 0x78\n').replace('nCount(0)','tCount()'))
g0=dict(zip(LAB,TEXTS))['ints']
TEXTS=[];LAB=[]
A('ints',g0)
A('retptr',g0.replace('    return &g_00000001420648D0;','    Registry_1406DB100* pRegistry = &g_00000001420648D0;\n    return pRegistry;'))
A('slots arr',g0.replace(PP,'struct Pair_1406DB100\n{\n    void* a[4];                                 // 0x00\n\n    Pair_1406DB100() : a() {}\n};\n'))
A('slots 12',g0.replace('    Pair_1406DB100 aSlots[3];                   // 0x00\n','    void* aSlots[12];                           // 0x00\n').replace(': nMask(',': aSlots(), nMask('))
A('slots 12b',g0.replace('    Pair_1406DB100 aSlots[3];                   // 0x00\n','    void* aSlots[12];                           // 0x00\n').replace(': nMask(0xFFFFF), pFirst(this), pLast(this)',': nMask(0xFFFFF), pFirst(this), pLast(this)').replace('nUnknown84(0)\n    {\n','nUnknown84(0)\n    {\n        for (int i = 0; i < 12; ++i)\n            aSlots[i] = nullptr;\n'))
A('two6',g0.replace(PP,P2).replace('aSlots[3];','aSlots[6];'))
A('three',g0.replace('    Pair_1406DB100 aSlots[3];                   // 0x00\n','    Pair_1406DB100 tSlot0;                      // 0x00\n    Pair_1406DB100 tSlot1;                      // 0x20\n    Pair_1406DB100 tSlot2;                      // 0x40\n'))
A('maskbody',g0.replace('nMask(0xFFFFF), ','').replace('nUnknown84(0)\n    {\n','nUnknown84(0)\n    {\n        nMask = 0xFFFFF;\n'))
A('maskbody1st',g0.replace(': nMask(0xFFFFF), pFirst(this), pLast(this), nCount(0), nUnknown80(0), nUnknown84(0)\n    {\n','\n    {\n        nMask = 0xFFFFF;\n        pFirst = this;\n        pLast = this;\n        nCount = 0;\n        nUnknown80 = 0;\n        nUnknown84 = 0;\n'))
A('bytebody',g0.replace('        : bHasValue(false)\n    {\n','    {\n        bHasValue = false;\n'))
A('bmaskint',g0.replace('unsigned long long nMask; ','unsigned long long nMask = 0xFFFFF; ').replace('nMask(0xFFFFF), ',''))
P3=PP.replace(' : p00(nullptr), p08(nullptr), p10(nullptr), p18(nullptr) {}',' { p10 = nullptr; p18 = nullptr; p00 = nullptr; p08 = nullptr; }')
A('revpair',g0.replace(PP,P3))
P4=PP.replace(' : p00(nullptr), p08(nullptr), p10(nullptr), p18(nullptr) {}',' { p00 = p08 = p10 = p18 = nullptr; }')
A('chainpair',g0.replace(PP,P4))
P5=PP.replace(' : p00(nullptr), p08(nullptr), p10(nullptr), p18(nullptr) {}',' { p18 = p10 = p08 = p00 = nullptr; }')
A('chainpair2',g0.replace(PP,P5))
TEXTS=[];LAB=[]
at='            atexit(sub_00000001415B95D0);\n'; assert at in g0
A('g0',g0)
A('void',g0.replace('extern "C" int atexit','extern "C" void atexit'))
A('inctor',g0.replace(at,'').replace('        : bHasValue(false)\n    {\n','        : bHasValue(false)\n    {\n        atexit(sub_00000001415B95D0);\n').replace('extern "C" int atexit(void (*pfn)());   // 0x000000014156E12C\nvoid sub_00000001415B95D0();   // 0x00000001415B95D0\n','').replace('#include <emmintrin.h>\n','extern "C" int atexit(void (*pfn)());   // 0x000000014156E12C\nvoid sub_00000001415B95D0();   // 0x00000001415B95D0\n'))
A('int84',g0.replace('unsigned int nUnknown80; ','int nUnknown80; ').replace('unsigned int nUnknown84; ','int nUnknown84; '))
A('84 first',g0.replace(', nUnknown80(0), nUnknown84(0)','').replace('nCount(0)\n    {\n','nCount(0)\n    {\n        nUnknown84 = 0;\n        nUnknown80 = 0;\n'))
A('flt',g0.replace('unsigned int nUnknown80; ','float fUnknown80;        ').replace('unsigned int nUnknown84; ','float fUnknown84;        ').replace('nUnknown80(0), nUnknown84(0)','fUnknown80(0), fUnknown84(0)'))
A('aggr',g0.replace('            new (&g_00000001420648D0) Registry_1406DB100();\n','            new (&g_00000001420648D0) Registry_1406DB100;\n'))
A('valbyte',g0.replace('    bool bHasValue;     ','    unsigned char bHasValue;'))
A('getref',g0.replace('new (&g_00000001420648D0) Registry_1406DB100();','Registry_1406DB100* p = &g_00000001420648D0;\n            new (p) Registry_1406DB100();'))
TEXTS=[];LAB=[]
import itertools as it
old=': nMask(0xFFFFF), pFirst(this), pLast(this), nCount(0), nUnknown80(0)\n    {\n'; assert old in f4
for p in it.permutations(['nMask = 0xFFFFF;','pFirst = this;','pLast = this;','nCount = 0;','nUnknown80 = 0;']):
    if p.index('pFirst = this;')>p.index('pLast = this;'): continue
    A(''.join(x[1] if x!='nCount = 0;' else 'c' for x in p),f4.replace(old,'\n    {\n'+''.join('        '+x+'\n' for x in p)))
