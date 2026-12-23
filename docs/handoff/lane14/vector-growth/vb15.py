import os
exec(open('/home/claude/s/en.py').read()); A=set(sys.argv[1:])
def e(v,*a,**k):
    if not A or v in A: en(v,*a,**k)
R=open('/home/claude/iblis-2r/queue/matched/140647EB0/candidate.cpp').read()
R=R.replace('// 0x0000000140647EB0\nRecord_140647EB0::Record','// 0x0000000140647EB0\n__declspec(noinline) Record_140647EB0::Record')
R=R.replace('            _InterlockedExchangeAdd(&pShared->nRefCount, 1);\n    }\n','            _InterlockedExchangeAdd(&pShared->nRefCount, 1);\n    }\n    Ref_140647EB0(Ref_140647EB0&& other) noexcept : pShared(@0@) { @1@ }\n    ~Ref_140647EB0();\n')
R=R.replace('    Record_140647EB0(const Record_140647EB0& other);\n','    Record_140647EB0(const Record_140647EB0& other);\n    Record_140647EB0(Record_140647EB0&& other) = default;\n')
R=R.replace('__declspec(noinline) Record_140647EB0::Record_140647EB0(const Record_140647EB0& other) = default;','static __declspec(noinline) Record_140647EB0* sub_0000000140647EB0(Record_140647EB0* pThis, const Record_140647EB0* pOther)\n{\n    pThis->n00 = pOther->n00;\n    pThis->tPair04 = pOther->tPair04;\n    pThis->n0C = pOther->n0C;\n    pThis->p10 = pOther->p10;\n    pThis->p18 = pOther->p18;\n    pThis->n20 = pOther->n20;\n    pThis->n21 = pOther->n21;\n    pThis->n22 = pOther->n22;\n    pThis->n23 = pOther->n23;\n    pThis->tQuad24 = pOther->tQuad24;\n    pThis->n34 = pOther->n34;\n    pThis->tPair38 = pOther->tPair38;\n    pThis->n40 = pOther->n40;\n    pThis->p48 = pOther->p48;\n    pThis->tRef.pShared = pOther->tRef.pShared;\n    if (pThis->tRef.pShared)\n        _InterlockedExchangeAdd(&pThis->tRef.pShared->nRefCount, 1);\n    pThis->n58 = pOther->n58;\n    return pThis;\n}\ninline Record_140647EB0::Record_140647EB0(const Record_140647EB0& other) { sub_0000000140647EB0(this, &other); }')
R=R.replace('    Ref_140647EB0(const Ref_140647EB0& other) :','    Ref_140647EB0() {}\n    Ref_140647EB0(const Ref_140647EB0& other) :')
def sb(s,a,b):
    assert a in s,a
    return s.replace(a,b)
V3=[('    Pair_140647EB0 tPair04;                     // 0x04\n    int n0C;                                    // 0x0C\n','    Vec3_1406FED90 tPair04;                     // 0x04\n','    pThis->n0C = pOther->n0C;\n'),
('    Pair_140647EB0 tPair38;                     // 0x38\n    int n40;                                    // 0x40\n','    Vec3_1406FED90 tPair38;                     // 0x38\n','    pThis->n40 = pOther->n40;\n'),
('    Quad_140647EB0 tQuad24;                     // 0x24\n    int n34;                                    // 0x34\n','    Five_1406FED90 tQuad24;                     // 0x24\n','    pThis->n34 = pOther->n34;\n')]
RR=[]
for k in range(16):
    s=R.replace('// A description record','struct Vec3_1406FED90 { float x, y, z; };\nstruct Five_1406FED90 { float a[5]; };\n// A description record')
    for q in range(3):
        if k>>q&1: s=sb(sb(s,V3[q][0],V3[q][1]),V3[q][2],'')
    if k&8: s=sb(s,'    int n00; ','    unsigned int n00; ') if 0 else sb(s,'unsigned char n20;                          // 0x20\n    unsigned char n21;','bool n20;                          // 0x20\n    unsigned char n21;')
    RR.append(s.replace('@0@','std::exchange(other.pShared, nullptr)').replace('@1@',''))
    RR.append(s.replace('@0@','other.pShared').replace('@1@','other.pShared = nullptr;'))
e('1406FED90','Record_140647EB0','@0@',[RR[1:8:2]],Ps=['nnn','ntn','nfn','ndn','nln'],arg='m',copyr='loop',umove='1406FF0D0',change='1406F6270')
if 0:
  e('1406FED90','Record_140647EB0',R,[['other.pShared','std::exchange(other.pShared, nullptr)'],['other.pShared = nullptr;','']],Ps=['nnn','nft','nnt'],arg='m',copyr='loop',umove='1406FF0D0',change='1406F6270')
D='Record_140839AF0* sub_0000000140839AF0(const Record_140839AF0*, const Record_140839AF0*, Record_140839AF0*);   // 0x0000000140839AF0\n'
POST['140836950']=[(D,'''struct Record_140839AF0
{
    unsigned long long a[17];               // 0x00
};
// 0x0000000140839AF0
static __declspec(noinline) Record_140839AF0* sub_0000000140839AF0(const Record_140839AF0* pFirst, const Record_140839AF0* pLast, Record_140839AF0* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
    return pDest;
}
''')]
POST['140836950']+=[('_Emplace_reallocate<const Record_140836950&>(Record_140836950* const pWhere, const Record_140836950& tValue)','_Emplace_reallocate<Owner_140836950*&>(Record_140836950* const pWhere, Owner_140836950*& pSource)')]
F='''    int n10@0@;            // 0x10
    unsigned char n14@0@;  // 0x14
    unsigned char n15@1@;  // 0x15
    short n16@2@;          // 0x16
    bool b18@0@;           // 0x18
    int n1C@3@;            // 0x1C
    int n20@4@;            // 0x20
'''
Z={'@0@':' = 0','@1@':' = 1','@2@':' = -1','@3@':' = 0x13','@4@':' = 3'}
def f(z): 
    s=F
    for k,x in Z.items(): s=s.replace(k,x if z else '')
    return s
bits='    unsigned short nA : 7;\n    unsigned short nB : 9;\n'
ptr=''.join('    void* p%02X%s;\n'%(o,'@Z@') for o in range(0x28,0x80,8))
X=[]
for ini in ('Record_140836950(Owner_140836950* pSource) : pOwner(pSource) { nA = 0; }','Record_140836950(Owner_140836950* pSource) { nA = 0; pOwner = pSource; }','Record_140836950(Owner_140836950* pSource) { pOwner = pSource; nA = 0; }'):
  for z8 in (' = nullptr',):
    X.append('''struct Record_140836950
{
    Owner_140836950* pOwner;           // 0x00
    void* p08 = nullptr;               // 0x08
'''+f(1)+bits+ptr.replace('@Z@',' = nullptr')+'''    int n80 = 0;                       // 0x80

    '''+ini+'\n};\n')
# the state as a record of its own, set from the owner
for ini in ('Record_140836950(Owner_140836950* pSource) : pOwner(pSource) {}','Record_140836950(Owner_140836950* pSource) { pOwner = pSource; }'):
    X.append('''struct State_140836950
{
    void* p08 = nullptr;               // 0x08
'''+f(1)+bits+'''    State_140836950() { nA = 0; }
};
struct Record_140836950
{
    Owner_140836950* pOwner;           // 0x00
    State_140836950 tState;            // 0x08
'''+ptr.replace('@Z@',' = nullptr')+'''    int n80 = 0;                       // 0x80

    '''+ini+'\n};\n')
base=X[1]; X=[base]
b0=base.replace(' = 0x13','').replace(' = 3;',';')
for body in ('nA = 0; n1C = 0x13; n20 = 3; pOwner = pSource;','n1C = 0x13; nA = 0; n20 = 3; pOwner = pSource;','n1C = 0x13; n20 = 3; nA = 0; pOwner = pSource;','n20 = 3; n1C = 0x13; nA = 0; pOwner = pSource;'):
    X.append(b0.replace('nA = 0; pOwner = pSource;',body))
b1=b0.replace(' = -1','').replace('n15 = 1','n15').replace('n14 = 0','n14').replace('b18 = 0','b18')
for body in ('n14 = 0; n15 = 1; n16 = -1; b18 = 0; nA = 0; n1C = 0x13; n20 = 3; pOwner = pSource;','n14 = 0; n15 = 1; n16 = -1; b18 = 0; n1C = 0x13; n20 = 3; nA = 0; pOwner = pSource;'):
    X.append(b1.replace('nA = 0; pOwner = pSource;',body))
# all pointers in the body after them
import re as _r
b2=b1.replace(' = nullptr','').replace('n10 = 0','n10').replace('n80 = 0','n80')
ps=' '.join('p%02X = nullptr;'%o for o in range(0x28,0x80,8))
for body in ('p08 = nullptr; n10 = 0; n14 = 0; n15 = 1; n16 = -1; b18 = 0; nA = 0; n1C = 0x13; n20 = 3; '+ps+' n80 = 0; pOwner = pSource;','p08 = nullptr; n10 = 0; n14 = 0; n15 = 1; n16 = -1; b18 = 0; n1C = 0x13; n20 = 3; nA = 0; '+ps+' n80 = 0; pOwner = pSource;'):
    X.append(b2.replace('nA = 0; pOwner = pSource;',body))
S=['p08 = nullptr;','n10 = 0;','n14 = 0;','n15 = 1;','n16 = -1;','b18 = 0;','n1C = 0x13;','n20 = 3;']; X=[]; TAG=[]
b2s=b2.replace('unsigned short nA : 7;','unsigned short nA : 3;\n    unsigned short nC : 4;')
for i in range(9):
  for j in range(i,9):
    q=S[:]; q.insert(j,'nC = 0;'); q.insert(i,'nA = 0;')
    X.append(b2s.replace('nA = 0; pOwner = pSource;',' '.join(q)+' '+ps+' n80 = 0; pOwner = pSource;')); TAG.append((i,j))
print(TAG[int(os.environ.get('SHOW','0'))])
X=[]; TAG=[]
Af=['void* p08%s;','int n10%s;','unsigned char n14%s;','unsigned char n15%s;','short n16%s;','bool b18%s;']
Av=[' = nullptr',' = 0',' = 0',' = 1',' = -1',' = false']
def mk(name,fs,vs,mode):
    n=[re.split(r'[ %]',f)[1 if f[0]!='u' else 2] for f in fs]; 
    if mode=='in': return 'struct %s { '%name+' '.join(f%v for f,v in zip(fs,vs))+' };\n'
    if mode=='agg': return 'struct %s { '%name+' '.join(f%'' for f in fs)+' };\n'
    if mode=='ctor': return 'struct %s { '%name+' '.join(f%'' for f in fs)+' %s() { '%name+' '.join(a+v+';' for a,v in zip(n,vs))+' } };\n'
    if mode=='init': return 'struct %s { '%name+' '.join(f%'' for f in fs)+' %s() : '%name+', '.join(a+'('+v[3:]+')' for a,v in zip(n,vs))+' {} };\n'
bt='unsigned short nA : 7; unsigned short nB : 9;'
Bs={'c1':'struct B { int n1C; int n20; %s B() { n1C = 0x13; n20 = 3; nA = 0; } };\n'%bt,'c2':'struct B { int n1C; int n20; %s B() { nA = 0; n1C = 0x13; n20 = 3; } };\n'%bt,'c3':'struct B { int n1C = 0x13; int n20 = 3; %s B() { nA = 0; } };\n'%bt,'c4':'struct B { int n1C; int n20; %s B() : n1C(0x13), n20(3) { nA = 0; } };\n'%bt,'c5':'struct B { int n1C; int n20; %s B() : n1C(0x13), n20(3), nA(0) {} };\n'%bt}
for m in ('in','agg','ctor','init'):
  for split in (6,5,2):
    for bk,b in Bs.items():
      for sup in (0,1):
        a=mk('A',Af[:split],Av[:split],m); r=''.join('    '+f%v+'\n' for f,v in zip(Af[split:],Av[split:]))
        ag=' = { '+', '.join(v[3:] for v in Av[:split])+' }' if m=='agg' else ''
        P11=ptr.replace('@Z@',' = nullptr')
        if sup: s=a+b+'struct S { A tA%s;\n%s B tB; };\n'%(ag,r)+'struct Record_140836950\n{\n    Owner_140836950* pOwner;\n    S tS;\n'
        else: s=a+b+'struct Record_140836950\n{\n    Owner_140836950* pOwner;\n    A tA%s;\n%s    B tB;\n'%(ag,r)
        X.append(s+P11+'    int n80 = 0;\n    Record_140836950(Owner_140836950* pSource) { pOwner = pSource; }\n};\n'); TAG.append((m,split,bk,sup))
open('/tmp/tag','w').write('\n'.join(map(str,TAG)))
e('140836950','Record_140836950','struct Owner_140836950;\n@0@',[X],Ps=['nnn'],arg='c',umove='140839AF0',copyr='move',change='1408391A0')
