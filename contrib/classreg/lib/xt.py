import re,evall as E
M=E.MI.strip()
def rp(a,b): return lambda s: s.replace(a,b) if a in s else None
def rx(a,b): return lambda s: (re.sub(a,b,s,flags=re.S) if re.search(a,s,re.S) else None)
AD='    pClass->AddMember(pMember);\n    return pMember;\n}'
def inF(f):
    def g(s):
        k=s.index("// Adds a class's first member."); r=f(s[k:]); return None if r is None else s[:k]+r
    return g
X={
 'none':lambda s:s,
 'assume':inF(rp(AD,'    __assume(pClass != 0);\n'+AD)),
 'retcall':inF(rp(AD,'    return Join(pClass, pMember);\n}')),
 'noparmcat':inF(lambda s:s),
 'p48set':rx(r'tTraits\.p48 = ([^;]*);',r'tTraits.SetKey(\1);'),
 'p48last':rx(r'tTraits\.p48 = ([^;]*);',r'void* pKey = \1; if (pKey) tTraits.p48 = pKey;'),
 'p48ret':rx(r'tTraits\.p48 = ([^;]*);',r'*(void**)((char*)this + 0x88) = \1;'),
 'p48mem':rx(r'tTraits\.p48 = ([^;]*);',r'Traits(this)->p48 = \1;'),
 'p48out':None,
 'thisret':inF(rp(M,'MemberInfo* pMember = pMemory ? (new (pMemory) T(pClass, szName, pValue))->Self() : 0;')),
 'nocls':inF(rp(M,'ClassInfo* p2 = pClass; MemberInfo* pMember = pMemory ? new (pMemory) T(p2, szName, pValue) : 0;')),
 'size':inF(rp('AllocateObject(sizeof(T), 8)','AllocateObject(sizeof(T), __alignof(T))')),
 'catpost':lambda s:s.replace(', szCategory(pClassIn ? pClassIn->szCategory : 0)',', szCategory(pClassIn->szCategory)') ,
 'catdef':rx(r'szCategory\(pClassIn \? pClassIn->szCategory : 0\)\s*\{',r'szCategory(0) { if (pClassIn) szCategory = pClassIn->szCategory;'),
 'virtret':rx(r'(\n    __forceinline Member1\(ClassInfo\* pClass, const char\* szName, void\* pValue\)\n        : Member1Base\(pClass, szName, pValue, &tTraits\))',r'\1, tTraits()'),
 'kindor':rx(r'nKind\(nKindIn\)',r'nKind(nKindIn & 0x1F | nKindIn & 0x80000000)'),
 'setf':lambda s:s,
 'kind2':rx(r'(MemberInfo\(int nKindIn, ClassInfo.*?\n    \{)',r'\1 nKind = nKindIn;'),
 'kind3':rx(r'(MemberInfo\(int nKindIn, ClassInfo.*?\n    \{)',r'\1 if (nKindIn < 0) nKind |= 0x80000000;'),
 'idx2':rx(r'(MemberInfo\(int nKindIn, ClassInfo.*?\n    \{)',r'\1 tIndex = Guid(-1);'),
 'v2':rx(r'(MemberInfo\(int nKindIn, ClassInfo.*?\n    \{)',r'\1 pValue = pValueIn;'),
 't2':rx(r'(MemberInfo\(int nKindIn, ClassInfo.*?\n    \{)',r'\1 pTraits = pTraitsIn;'),
 'c2':rx(r'(MemberInfo\(int nKindIn, ClassInfo.*?\n    \{)',r'\1 pClass = pClassIn;'),
 't3':rx(r'(pVtbl = g_\w+;)(\n    \}\n\};\n\nstruct Member1 )',r'\1 this->pTraits = pTraits;\2'),
 'k3':rx(r'(pVtbl = g_\w+;)(\n    \}\n\};\n\nstruct Member1 )',r'\1 this->nKind = nKind | 0;\2'),
 'k4':rx(r'(pVtbl = g_\w+;)(\n    \}\n\};\n\nstruct Member1 )',r'\1 if (nKind & 0x80000000) this->nKind = nKind;\2'),
 'mid':rx(r'struct Member1Base : MemberInfo\n',r'struct Mid : MemberInfo { __forceinline Mid(int k, ClassInfo* c, const char* n, void* v, void* t) : MemberInfo(k, c, n, v, t) { pVtbl = g_mid; } };\nstruct Member1Base : Mid\n'),
}
for k in ('retcall','noparmcat','p48set','p48last','p48ret','p48mem','thisret','size','setf','virtret','nocls','kindor'): X.pop(k,None)
X.update({
 'as_new':inF(rp('    '+M,'    __assume(pClass != 0);\n    '+M)),
 'as_ctor':rx(r'(MemberInfo\(int nKindIn, ClassInfo.*?\n    \{)',r'\1 __assume(pClassIn != 0);'),
 'as_cat':lambda s:s.replace('szCategory(pClassIn ? pClassIn->szCategory : 0)','szCategory(CategoryOf(pClassIn))',1),
 'as_mem':inF(rp(AD,'    __assume(pMember != 0);\n'+AD)),
 'as_add':inF(rp('    pClass->AddMember(pMember);\n    return pMember;\n}','    pClass->AddMember(pMember);\n    __assume(pClass != 0);\n    return pMember;\n}')),
 'as_ret':inF(rp('    pClass->AddMember(pMember);\n    return pMember;\n}','    pClass->AddMember(pMember);\n    __assume(pMember != 0);\n    return pMember;\n}')),
 'as_cls':rx(r'(ClassInfo\* pClass = NewClassInfo\(\);\n)',r'\1    __assume(pClass != 0);\n'),
 'as_fin':rx(r'(\n    pClass->Finish)',r'\n    __assume(pClass != 0);\1'),
 'as_fin2':rx(r'(\n    return pClass;)',r'\n    __assume(pClass != 0);\1'),
 'as_obj':rx(r'(\n    return pClass;)',r'\n    __assume(pObject != 0);\1'),
 'as_obj1':rx(r'(ClassInfo\* pClass = NewClassInfo\(\);\n)',r'\1    __assume(pObject != 0);\n'),
})
X={k:v for k,v in X.items() if v}
def post(k,s):
    if k=='retcall': s=s.replace("// Adds a class's first member.","inline MemberInfo* Join(ClassInfo* pClass, MemberInfo* pMember) { pClass->AddMember(pMember); return pMember; }\n// Adds a class's first member.")
    if k=='thisret': s=re.sub(r'(struct MemberInfo\n\{\n)',r'\1    MemberInfo* Self() { return this; }\n',s)
    if k=='p48set': s=re.sub(r'(struct Traits\w+\n\{\n)',r'\1    void SetKey(void* p) { p48 = p; }\n',s)
    if k=='p48mem': s=s.replace('struct Member1 : ','template <class T> inline auto Traits(T* p) -> decltype(&p->tTraits) { return &p->tTraits; }\nstruct Member1 : ')
    if k=='as_cat': s=re.sub(r'(struct MemberInfo\n\{\n)',r'\1    static __forceinline const char* CategoryOf(ClassInfo* p) { __assume(p != 0); return p->szCategory; }\n',s)
    if k=='mid': s=s.replace('struct Mid :','extern const char g_mid[];\nstruct Mid :').replace(': MemberInfo(0x7,',': Mid(0x7,').replace(': MemberInfo((int)0x80000013,',': Mid((int)0x80000013,').replace(': MemberInfo(0x13, pC',': Mid(0x13, pC')
    return s
_N="""inline ClassInfo* NewClassInfo()
{
    void* pMemory = AllocateObject(sizeof(ClassInfo), 8);
    return pMemory ? new (pMemory) ClassInfo() : 0;
}
"""
def ncv(t): return lambda s: s.replace(_N,t) if _N in s else None
X.update({
 'nc_if':ncv("inline ClassInfo* NewClassInfo()\n{\n    void* pMemory = AllocateObject(sizeof(ClassInfo), 8);\n    if (!pMemory)\n        return 0;\n    return new (pMemory) ClassInfo();\n}\n"),
 'nc_pre':ncv("inline ClassInfo* NewClassInfo()\n{\n    void* pMemory = AllocateObject(sizeof(ClassInfo), 8);\n    ClassInfo* pClass = 0;\n    if (pMemory)\n        pClass = new (pMemory) ClassInfo();\n    return pClass;\n}\n"),
 'nc_mem':ncv("inline ClassInfo* NewClassInfo()\n{\n    ClassInfo* pClass = (ClassInfo*)AllocateObject(sizeof(ClassInfo), 8);\n    if (pClass)\n        new (pClass) ClassInfo();\n    return pClass;\n}\n"),
 'nc_body':lambda s:s.replace(' : szCategory("General"), n10(-1), n1C(0), p20(0), p28(0), p30(0), p38(0) {}',' { szCategory = "General"; n10 = -1; n1C = 0; p20 = 0; p28 = 0; p30 = 0; p38 = 0; }'),
 'f_fun':inF(lambda s: s.replace('    void* pMemory = AllocateObject(sizeof(T), 8);\n    '+M+'\n','    MemberInfo* pMember = Create<T>(pClass, szName, pValue);\n') if '    void* pMemory = AllocateObject(sizeof(T), 8);\n    '+M+'\n' in s else None),
 'f_fun2':inF(lambda s: s.replace('    void* pMemory = AllocateObject(sizeof(T), 8);\n    '+M+'\n','    MemberInfo* pMember = Create1<T>(pClass, szName, pValue);\n') if '    void* pMemory = AllocateObject(sizeof(T), 8);\n    '+M+'\n' in s else None),
 'f_add':inF(lambda s: s.replace('    pClass->AddMember(pMember);\n    return pMember;\n}','    AddTo(pClass, pMember);\n    return pMember;\n}')),
 'f_ref':inF(lambda s: s.replace('AddFirst(ClassInfo* pClass','AddFirst(ClassInfo* const& pClass')),
 'f_noinl':lambda s: s.replace('__forceinline MemberInfo* AddFirst','inline MemberInfo* AddFirst'),
 'f_lam':inF(lambda s: s.replace(M,'MemberInfo* pMember = [&]() -> MemberInfo* { return pMemory ? new (pMemory) T(pClass, szName, pValue) : 0; }();') if M in s else None),
})
_p=post
def post(k,s):
    s=_p(k,s); g="// Adds a class's first member."
    if k=='f_fun': s=s.replace(g,"template <class T>\ninline T* Create(ClassInfo* pClass, const char* szName, void* pValue)\n{\n    void* pMemory = AllocateObject(sizeof(T), 8);\n    if (!pMemory)\n        return 0;\n    return new (pMemory) T(pClass, szName, pValue);\n}\n\n"+g)
    if k=='f_fun2': s=s.replace(g,"template <class T>\ninline T* Create1(ClassInfo* pClass, const char* szName, void* pValue)\n{\n    void* pMemory = AllocateObject(sizeof(T), 8);\n    return pMemory ? new (pMemory) T(pClass, szName, pValue) : 0;\n}\n\n"+g)
    if k=='f_add': s=s.replace(g,"inline void AddTo(ClassInfo* pClass, MemberInfo* pMember) { pClass->AddMember(pMember); }\n"+g)
    return s
def _bd(f):
    def g(s):
        k=s.rindex('\nClassInfo* sub_'); r=f(s[k:]); return None if r is None or r==s[k:] else s[:k]+r
    return g
def _chain(b):
    L=re.findall(r'\n    (?:MemberInfo\* )?pLast = (.*);',b)
    if not L or 'pLast->pClass' in b or 'pNone' in b: return None
    e=L[0]+''.join('\n        '+x[len('pLast'):] for x in L[1:]); i=b.index('\n    MemberInfo* pLast'); j=b.rindex('    pLast = '); j=b.index('\n',j) if '    pLast = ' in b else b.index('\n',i+1)
    return b[:i]+'\n    '+e+';'+b[j:]
def _sepv(b):
    if 'pLast->pClass' in b or 'pNone' in b: return None
    n=[1]; out=[]
    for l in b.split('\n'):
        m=re.match(r'    (?:MemberInfo\* )?pLast = (.*)$',l)
        if m: x=m.group(1).replace('pLast->','pMember%d->'%(n[0]-1)); out.append('    MemberInfo* pMember%d = %s'%(n[0],x)); n[0]+=1
        else: out.append(l)
    return '\n'.join(out)
X.update({
 'o_chain':_bd(_chain),'o_sep':_bd(_sepv),
 'o_nolast':_bd(lambda b: re.sub(r'\n    pLast = (?!.*\n    pLast = )(.*;\n    pClass->Finish)',r'\n    \1',b,flags=re.S) if b.count('\n    pLast = ') else None),
 'o_size':_bd(lambda b: re.sub(r'(    pClass->szName = [^\n]*\n)(    pClass->nSize = [^\n]*\n)',r'\2\1',b)),
 'o_ret':_bd(lambda b: b.replace('pClass->Finish(pObject);\n    return pClass;','ClassInfo* pResult = pClass;\n    pResult->Finish(pObject);\n    return pResult;')),
 'o_ref':_bd(lambda b: b.replace('ClassInfo* pClass = NewClassInfo();','ClassInfo* pNew = NewClassInfo();\n    ClassInfo* const pClass = pNew;')),
 'o_low':_bd(lambda b: b.replace('    MemberInfo* pLast = ','    MemberInfo* pLast;\n    pLast = ')),
 'o_top':_bd(lambda b: b.replace('    MemberInfo* pLast = ','    pLast = ').replace('{\n','{\n    MemberInfo* pLast;\n',1)),
 'o_scope':_bd(lambda b: b.replace('    MemberInfo* pLast = ','    {\n    MemberInfo* pLast = ').replace('    pClass->Finish','    }\n    pClass->Finish')),
 'o_obj':_bd(lambda b: b.replace('pClass->Finish(pObject)','pClass->Finish((void*)pObject)').replace('{\n','{\n    char* const pBase = pObject;\n',1).replace('pObject +','pBase +')),
 'a_add':lambda s: s.replace('''        pClass->AddMember(pMember);
        return pMember;''','''        ClassInfo* pOwner = pClass;
        pOwner->AddMember(pMember);
        return pMember;'''),
 'a_own':lambda s: s.replace('T(pClass, szName, pValue) : 0;\n        pClass->AddMember','T(this->pClass, szName, pValue) : 0;\n        this->pClass->AddMember'),
})
_C='szCategory(pClassIn ? pClassIn->szCategory : 0)'
def _cv(body): return lambda s: (re.sub(r'(MemberInfo\(int nKindIn, ClassInfo[^{]*?),?\s*szCategory\(pClassIn \? pClassIn->szCategory : 0\)(\s*\{)',r'\1\2 '+body.replace('\\','\\\\'),s,count=1,flags=re.S))
X.update({
 'cv_if':_cv('if (pClassIn) szCategory = pClassIn->szCategory; else szCategory = 0;'),
 'cv_ifn':_cv('if (!pClassIn) szCategory = 0; else szCategory = pClassIn->szCategory;'),
 'cv_this':_cv('szCategory = pClass ? pClass->szCategory : 0;'),
 'cv_plain':_cv('szCategory = pClassIn->szCategory;'),
 'cv_thisp':_cv('szCategory = pClass->szCategory;'),
 'cv_loc':_cv('const char* p = 0; if (pClassIn) p = pClassIn->szCategory; szCategory = p;'),
 'cv_fn':lambda s:_cv('szCategory = Category();')(s).replace('    void SetKind(int k','    const char* Category() const { return pClass ? pClass->szCategory : 0; }\n    void SetKind(int k',1) if 0 else re.sub(r'(struct MemberInfo\n\{\n)',r'\1    const char* Category() const { return pClass ? pClass->szCategory : 0; }\n',_cv('szCategory = Category();')(s)),
 'cv_fnp':lambda s:re.sub(r'(struct MemberInfo\n\{\n)',r'\1    static const char* CategoryOf(const ClassInfo* p) { return p ? p->szCategory : 0; }\n',s.replace(_C,'szCategory(CategoryOf(pClassIn))',1)),
 'cv_set':lambda s:re.sub(r'(struct MemberInfo\n\{\n)',r'\1    void SetClass(ClassInfo* p) { pClass = p; szCategory = p ? p->szCategory : 0; }\n',_cv('SetClass(pClassIn);')(s)),
 'cv_set2':lambda s:re.sub(r'(struct MemberInfo\n\{\n)',r'\1    void SetClass(ClassInfo* p) { pClass = p; szCategory = p ? p->szCategory : 0; }\n',_cv('SetClass(pClassIn);')(s)).replace(', pClass(pClassIn)','',1),
 'cv_md':lambda s:s.replace("    pClass->AddMember(pMember);\n    return pMember;\n}","    pClass->AddMember(pMember);\n    return pMember;\n}"),
})
