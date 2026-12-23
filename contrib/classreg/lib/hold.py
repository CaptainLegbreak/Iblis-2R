import sys,re,itertools,random,collections; tgs=sys.argv[1].split(','); sys.argv=['x']
import auto; from auto import gen,OPT; import mass
H={ # decl, init, use expr
'plain':('','ClassInfo* pClass = NewClassInfo();','pClass'),
'agg':('template <class T> struct Holder { T v; };\n','Holder<ClassInfo*> t = { NewClassInfo() };','t.v'),
'ctor':('struct Holder { ClassInfo* v; Holder(ClassInfo* p) : v(p) {} };\n','Holder t(NewClassInfo());','t.v'),
'ctorb':('struct Holder { ClassInfo* v; Holder(ClassInfo* p) { v = p; } };\n','Holder t(NewClassInfo());','t.v'),
'conv':('struct Holder { ClassInfo* v; Holder(ClassInfo* p) : v(p) {} operator ClassInfo*() const { return v; } ClassInfo* operator->() const { return v; } };\n','Holder t(NewClassInfo());','t'),
'asg':('struct Holder { ClassInfo* v; };\n','Holder t; t.v = NewClassInfo();','t.v'),
'const':('','ClassInfo* const pClass = NewClassInfo();','pClass'),
'ref':('','ClassInfo* p0 = NewClassInfo(); ClassInfo*& pClass = p0;','pClass'),
'two':('','ClassInfo* p0 = NewClassInfo(); ClassInfo* pClass = p0;','pClass'),
'agg2':('struct Holder { ClassInfo* v; void* pObject; };\n','Holder t = { NewClassInfo(), pObject };','t.v'),
'agg3':('struct Holder { ClassInfo* v; MemberInfo* pLast; };\n','Holder t = { NewClassInfo(), 0 };','t.v'),
'arr':('','ClassInfo* t[1] = { NewClassInfo() };','t[0]'),
}
def desc(body): return body
def variants(v):
    out=[]
    for eopt in ([],['-e']):
        OPT[:]=eopt; s,_=gen(int(v,16),0)
        m=re.search(r'ClassInfo\* sub_%016X\(char\* pObject\)\n\{\n'%int(v,16),s)
        hd,bd=s[:m.start()],s[m.start():]
        hd=hd.replace(re.search(r'(// Registers the class[^\n]*\n// 0x\w+\n)$',hd).group(1) if re.search(r'(// Registers the class[^\n]*\n// 0x\w+\n)$',hd) else '\0','')
        for k,(d,i,u) in H.items():
            b=bd.replace('ClassInfo* pClass = NewClassInfo();','@@'); b=re.sub(r'(?<!->)\bpClass\b',u,b).replace('@@',i)
            for nc in range(6):
                h=hd
                N='''inline ClassInfo* NewClassInfo()
{
    void* pMemory = AllocateObject(sizeof(ClassInfo), 8);
    return pMemory ? new (pMemory) ClassInfo() : 0;
}
'''
                assert N in h
                if nc==1: h=h.replace(N,'inline ClassInfo* NewClassInfo()\n{\n    void* pMemory = AllocateObject(sizeof(ClassInfo), 8);\n    if (!pMemory) return 0;\n    return new (pMemory) ClassInfo();\n}\n')
                if nc==2: h=h.replace(N,'inline ClassInfo* NewClassInfo()\n{\n    void* pMemory = AllocateObject(sizeof(ClassInfo), 8);\n    ClassInfo* p = 0;\n    if (pMemory) p = new (pMemory) ClassInfo();\n    return p;\n}\n')
                if nc==3: h=h.replace(N,'template <class T> inline T* NewObj()\n{\n    void* pMemory = AllocateObject(sizeof(T), 8);\n    T* p = pMemory ? new (pMemory) T() : 0;\n    return p;\n}\ninline ClassInfo* NewClassInfo() { return NewObj<ClassInfo>(); }\n')
                if nc==4: h=h.replace(' : szCategory("General"), n10(-1), n1C(0), p20(0), p28(0), p30(0), p38(0) {}',' { szCategory = "General"; n10 = -1; n1C = 0; p20 = 0; p28 = 0; p30 = 0; p38 = 0; }')
                if nc==5: h=h.replace('ClassInfo() : szCategory("General"), n10(-1),','ClassInfo() : szName(0), szCategory("General"), n10(-1), nSize(0),')
                for bv in range(3):
                    b2=b
                    if bv==1: b2=re.sub(r'->szName = ("[^"]*");\n(\s+)\S+->nSize = (\w+);',r'->Describe(\1, \3);',b)
                    if bv==2: b2=re.sub(r'(    )(\S+)->szName = ("[^"]*");\n(\s+)\S+->nSize = (\w+);',r'\1ClassInfo* pD = \2; pD->szName = \3; pD->nSize = \5;',b)
                    h2=h.replace('    void Finish(void*','    void Describe(const char* s, int n) { szName = s; nSize = n; }\n    void Finish(void*') if bv==1 else h
                    out.append(((k,nc,bv,'e' if eopt else ''),h2+d+b2))
    return out
if __name__=='__main__':
    for v in tgs:
        V=variants(v); R=mass.score(int(v,16),[x[1] for x in V]); print(v,len(V),collections.Counter(R).most_common(4))
        seen=collections.defaultdict(list)
        for r,x in zip(R,V): seen[r].append(x[0])
        for r in sorted(seen)[:5]: print('  ',r,len(seen[r]),seen[r][:5])
