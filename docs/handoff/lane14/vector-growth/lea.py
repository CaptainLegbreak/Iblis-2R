import sys,re,subprocess,os
sys.path.insert(0,'/home/claude/s'); R='/home/claude/iblis-2r'; os.chdir(R)
base=open('work/1405587A0/candidate.cpp').read()
A='''        const Ref_1405587A0* pFirst = tOther.pData;
        const Ref_1405587A0* pLast = tOther.pData + tOther.nSize;
        unsigned long long nCount = pLast - pFirst;
'''
assert A in base
T='const Ref_1405587A0*'
V={
'base':A,
'cref':A.replace(T+' pFirst',T+' const& pFirst'),
'begin':f'{T} pFirst = tOther.pData; {T} pLast = pFirst + tOther.nSize; unsigned long long nCount = pLast - pFirst;\n',
'cnt':f'{T} pFirst = tOther.pData; unsigned long long nCount = tOther.nSize; {T} pLast = pFirst + nCount;\n',
'bytes':f'{T} pFirst = tOther.pData; unsigned long long nB = tOther.nSize * 16; {T} pLast = ({T})((char*)pFirst + nB); unsigned long long nCount = (long long)nB / 16;\n',
'vol':f'{T} pLast = tOther.pData + tOther.nSize; {T} pFirst = tOther.pData; unsigned long long nCount = pLast - pFirst;\n',
'idx':f'{T} pFirst = &tOther.pData[0]; {T} pLast = &tOther.pData[tOther.nSize]; unsigned long long nCount = pLast - pFirst;\n',
'inc':f'{T} pLast = tOther.pData; {T} pFirst = pLast; pLast += tOther.nSize; unsigned long long nCount = pLast - pFirst;\n',
'sub':f'{T} pFirst = tOther.pData; {T} pLast = pFirst - -(long long)tOther.nSize; unsigned long long nCount = pLast - pFirst;\n',
'u64':f'unsigned long long nF = (unsigned long long)tOther.pData; {T} pFirst = ({T})nF; {T} pLast = ({T})(nF + tOther.nSize * 16); unsigned long long nCount = pLast - pFirst;\n',
'tpl':f'E_ tE(tOther.pData, tOther.nSize); {T} pFirst = tE.f; {T} pLast = tE.l; unsigned long long nCount = pLast - pFirst;\n',
}
F={'for':'for (; a != b; ++a, ++d) new (d) Object_1405587A0(*a);','while':'while (a != b) { new (d) Object_1405587A0(*a); ++d; ++a; }','post':'while (a != b) new (d++) Object_1405587A0(*a++);','bo':'B_ t(d); for (; a != b; ++a) t.Emplace(*a);','nptr':'for (; a != b; ++a) { if (d) new (d) Object_1405587A0(*a); d++; }','cref':'const Object_1405587A0* const& a_ = a; for (; a_ != b; ++a, ++d) new (d) Object_1405587A0(*a_);'}
pre='struct E_ { const Ref_1405587A0* f; const Ref_1405587A0* l; __forceinline E_(const Ref_1405587A0* p, unsigned long long n) : f(p), l(p + n) {} };\n'
bo='struct B_ { Object_1405587A0* f; Object_1405587A0* l; B_(Object_1405587A0* p) : f(p), l(p) {} __forceinline void Emplace(const Object_1405587A0& t) { new (l) Object_1405587A0(t); ++l; } };\n'
for k,v in V.items():
    t=base.replace(A,v).replace('// A vector with room',pre+'// A vector with room',1)
    t=t[:t.index('\nvoid FTest1')]+'\n'+bo+''.join('void FT_%s_(Object_1405587A0* d, const Object_1405587A0* a, const Object_1405587A0* b) { %s }\n'%(n,s) for n,s in F.items())
    open('work/1405587A0/candidate.cpp','w').write(t); subprocess.run(['mm','1405587A0'],capture_output=True)
    o=subprocess.run(['fa','1405587A0','FT_',r'lea rbp, \[r\w+ \+ r'],capture_output=True,text=True).stdout
    print(k,re.sub(r'\?FT_(\w+)_@@\S+ \d+\n','\\1:',o).replace('\n',' ')[:600])
open('work/1405587A0/candidate.cpp','w').write(base)
