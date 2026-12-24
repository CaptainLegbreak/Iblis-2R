import sys,os,re; sys.path[:0]=[__import__('os').path.dirname(__import__('os').path.abspath(__file__))]
_v=[a for a in sys.argv[1:] if not a.startswith('-')]; OPT=[a for a in sys.argv[1:] if a.startswith('-')]; sys.argv=['x']
import rg
from rgen import *
Q=__import__('os').path.abspath(__file__).rsplit('/contrib/',1)[0]+'/queue/matched/'
STR={0x1407793C0:'StringMember',0x140779430:'IntMember'}
def cstr(s): return '"'+s.replace('\\','\\\\').replace('"','\\"').replace('\n','\\n')+'"'
def parse(va):
    ev=rg.events(va); out=[]; st=[]; cur=None; cls={}; prob=[]; stk={}; nal=0; nset=0; pend=[]
    for e in ev:
        k=e[1]
        if k=='call':
            t,a=e[2],e[3]
            if t==('g',0x141CF8060):
                nal+=1; cur=dict(size=a['rcx'][1] if a['rcx'][0]=='imm' else None); 
            elif t==0x140771E50: pass
            elif t==0x14077BC90:
                out.append(('add',cur)); cur=None; stk={}
            elif t==0x14077BD00: out.append(('finish',))
            elif t==0x140772850: cur['slots']=1
            elif t in(0x140E82F80,0x140E82EE0,0x140EE54D0,0x140EE7900,0x140EE7980,0x140EE7940,0x140EE7B00,0x140EE7B50,0x140E82F10,0x140EE59B0,0x14077DB70,0x140771F30,0x140E7E5B0,0x140E7E560,0x140779190): pass
            elif t in(0x1407737E0,0x1405AD780,0x140779670,0x140EE53A0,0x140EE5870,0x140778D70): pass
            elif t==0x1402DCFB0: out.append(('none',)) ; 
            elif t==0x14077DC50: pend.append(1); out.append(('merge',dict(stk),a['rcx'],a['rdx'])); 
            elif t==0x1414DF870: pass
            elif isinstance(t,int) and a['r8'][0]=='addr' and cur is not None and 'ctor' not in cur: cur.update(ctor=t,name=rg.cs(a['r8'][1]),off=a['r9'])
            elif t==0x140EFBD20: out.append(('sub',t,'Annotations',a['r8']))
            elif isinstance(t,int) and a['rdx'][0]=='addr': out.append(('sub',t,rg.cs(a['rdx'][1]),a['r8']))
            else: prob.append('%x call %s'%(e[0],'%X'%t if isinstance(t,int) else t)); out.append(('unk',t))
        elif k=='st':
            b,d,v,sz=e[2],e[3],e[4],e[5]
            if b[0] in('sp','stk'): stk[(b[1] if len(b)>1 and isinstance(b[1],int) else 0)+d]=v; continue
            if nal==1:
                if d==0x18 and v[0]=='imm' and sz==4: cls['size']=v[1]
                if d==0 and v[0]=='addr' and b[0]!='ret': cls['name']=rg.cs(v[1])
                if d==8 and v[0]=='addr' and b[0]!='ret': cls['cat']=rg.cs(v[1])
            elif b[0]=='load' and d==8 and v[0]=='addr' : out.append(('cat',rg.cs(v[1])))
            elif cur is not None:
                if b[0]=='ret' or (b[0]=='plus' and b[1][0]=='ret'):
                    o=d+(b[2] if b[0]=='plus' else 0)
                    if b[0]=='plus' and b[1][0]=='plus': continue
                    if o==8 and sz==4 and b[0]=='ret': cur['kind']=v[1]
                    if o==0x10 and b[0]=='ret': cur['off']=v
                    if o==0x30 and b[0]=='ret': cur['name']=rg.cs(v[1]) if v[0]=='addr' else v
                    if o==0 and v[0]=='addr': cur.setdefault('vt',[]).append(v[1])
                    if o==0x88 and b[0]=='ret': cur['extra']=v[1] if v[0]=='addr' else 0
        
    return cls,out,prob
def off(v): return 'pObject + 0x%X'%v[1] if v[0]=='obj' else 'pObject /*%s*/'%(v,)
def sep(s):
    # tables the linker folded: each class keeps a name of its own
    seen={}
    def o(m):
        g=m.group(2); seen[g]=seen.get(g,0)+1; k=seen[g]
        if k==1: return m.group(0)
        n='g_%s_%s'%(g,['','','Second','Third','Fourth','Fifth','Sixth','Seventh','Eighth','Ninth','Tenth','Eleventh','Twelfth','Thirteenth','Fourteenth','Fifteenth','Sixteenth'][k])
        return m.group(0).replace('g_'+g+'[]',n+'[]').replace('pVtbl = g_%s;'%g,'pVtbl = %s;'%n)
    return re.sub(r'(extern const char g_([0-9A-F]{16})\[\];   // 0x[0-9A-F]{16}\n(?:extern long long[^\n]*\n)?// Stands in.*?pVtbl = g_\2;)',o,s,flags=re.S)
def asm(s):
    k=s.index("// Adds a class's first member."); x='    pClass->AddMember(pMember);\n'; i=s.index(x,k)
    return s[:i]+'    __assume(pClass != 0);\n'+s[i:]
def gen(va,w=0):
    cls,out,prob=parse(va); S=[]; decls=[]; nodes={}; ext_=[]; needset=set(); A=0; tr=[]; fns={}; first=1; n=0
    def P(t,x): 
        nonlocal first
        r=('MemberInfo* pLast = AddFirst<%s>(pClass, %s, %s);' if first else 'pLast = pLast->Add<%s>(%s, %s);')%(t,cstr(x['name']),off(x['off'])); first=0; return r
    i=0; NB=[]
    while i<len(out):
        o=out[i]; i+=1
        if o[0]=='add':
            x=o[1]
            if 'ctor' in x:
                c=x['ctor']
                T=STR.get(c) or 'Member_%X'%c
                OUT.setdefault(T,('0x%X'%(x['size']-0x28),c,''))
                if T not in ext_: ext_.append(T)
                S.append(P(T,x))
            else:
                sz='%X'%x['size']; key=(sz,x.get('kind'),tuple(x.get('vt',[])),x.get('extra'),first)
                if sz not in TRA: prob.append('node size '+sz); S.append('// node %s'%x); first=0; continue
                if key not in nodes:
                    nodes[key]='Member%d'%(len(nodes)+1); kd=x['kind']
                    NB.append(node(nodes[key],sz,'0x%X, %s'%(kd&0x7FFFFFFF,'true' if kd&0x80000000 else 'false'),x['vt'][-1],x.get('extra',0),None,0 if first and '-f' not in OPT else 1))
                    if not first or '-f' in OPT: A=1
                    if sz not in tr: tr.append(sz)
                S.append(P(nodes[key],x))
        elif o[0]=='sub':
            if o[1] not in decls: decls.append(o[1])
            S.append('pLast = pLast->sub_%016X(%s, %s);'%(o[1],cstr(o[2]),off(o[3])))
        elif o[0]=='cat': S.append('pLast->pClass->szCategory = %s;'%cstr(o[1]))
        elif o[0]=='merge':
            m=o; fn=None; cap=None; none=any(q[0]=='none' for q in out[max(0,i-2):i-1])
            base=m[3][1] if m[3][0]=='sp' else None
            F={k-base:v for k,v in m[1].items() if base is not None and 0<=k-base<0x68}
            fl=F.get(0,('imm',0))[1]; cap=F.get(0x58); n50=F.get(0x50,('imm',0))[1]; fn=F.get(0x10)
            capS=rg.cs(cap[1]) if cap and cap[0]=='addr' else None
            if m[2][0]=='sp': # joined into another
                j=out[i] if i<len(out) else None
                F2={k-m[2][1]:v for k,v in m[1].items()}; fn2=F2.get(0x10)
                f2=fn2[1] if fn2 and fn2[0]=='addr' else 0
                fns[f2]=1; needset|={'cap','cpy'}
                S.append('pNone = sub_00000001402DCFB0(0);'); S.append('pLast = pLast->Apply(Settings(Settings(%s), (void*)sub_%016X, pNone));'%(cstr(capS) if capS else '0 /*?*/',f2)); i+=1; continue
            if fn and fn[0]=='addr' and none: fns[fn[1]]=1; needset.add('on'); S.append('pLast = pLast->Apply(Settings((void*)sub_%016X));'%fn[1])
            elif capS: needset.add('cap'); S.append('pLast = pLast->Apply(Settings(%s));'%cstr(capS))
            elif fl==8: needset|={'none','kind'}; S.append('pLast = pLast->Apply(Settings::Kind(0x%X));'%n50)
            else: prob.append('settings %s'%F); S.append('// settings %s'%{hex(k):rg.f(v) for k,v in F.items()})
        elif o[0]=='unk': S.append('// call %s'%('%X'%o[1] if isinstance(o[1],int) else o[1],))
    if any(x.startswith('pNone =') for x in S): S[S.index('pNone = sub_00000001402DCFB0(0);')]='void* '+'pNone = sub_00000001402DCFB0(0);'
    fd=''
    for f in sorted(fns):
        p=None
        try:
            t=open(Q+'%X/candidate.cpp'%f).read(); m=re.search(r'// 0x%016X\n(.*)\n'%f,t); p=m.group(1)
        except Exception: pass
        fd+=(p or 'void sub_%016X()'%f)+';   // 0x%016X\n'%f
    st=[k for k in ('none','kind','cap','on','cpy') if k in needset]
    s=(INC if st else '')+HEAD%{'DECL':''.join(decl(d) for d in decls),'A':A,'S':1 if st else 0}+''.join(ext(t) for t in ext_)+FIRST
    if tr: s+=STO+(SLOT if set(tr)&{'D0','D8'} else '')+''.join(TRA[t] for t in tr)+''.join(NB)
    if st: s+=(V3264 if needset&{'on','cpy'} else '')+fd+SETB(*st)
    s+=body(va,cls.get('name'),cls.get('size'),cls.get('cat'),S,w)
    if '-k' in OPT: s=s.replace('        pValue = pValueIn;\n        SetKind(nKindIn, bList);\n','        SetKind(nKindIn, bList);\n        pValue = pValueIn;\n')
    if '-e' not in OPT: s=tor(s)
    if '-s' not in OPT: s=sep(s)
    if '-a' in OPT: s=s.replace('    pClass->AddMember(pMember);\n    return pMember;\n}','    __assume(pClass != 0);   // the allocation is not checked\n    pClass->AddMember(pMember);\n    return pMember;\n}') if 0 else asm(s)
    return s,prob
def variants(va):
    import itertools,mass
    J=[]; seen=set()
    for w,e,f,S_,a_,k_ in itertools.product((0,1),(0,1),(0,1),(0,1),(0,1),(0,1)):
        OPT[:]=[x for x,y in (('-e',e),('-f',f),('-s',S_),('-a',a_),('-k',k_)) if y]; s,_=gen(va,w); n=''.join(x for x,y in zip('wefsak',(w,e,f,S_,a_,k_)) if y) or '-'
        if s not in seen: seen.add(s); J.append((n,s))
    O=mass.orig(va); C=mass.code(va,[s for _,s in J]); R=sorted([(mass.diff(O,c),n,s) for (n,s),c in zip(J,C)],key=lambda x:x[0])
    wr(va,R[0][2]); print('%X'%va,' '.join('%s:%d'%(n,r) for r,n,_ in R[:10]))
if __name__=='__main__' and '-v' in OPT:
    for a in _v: variants(int(a,16))
elif __name__=='__main__':
    for a in _v:
        s,p=gen(int(a,16),'-w' in OPT); wr(int(a,16),s); print(a,p or 'ok')
        if '-p' in OPT: print(s[s.index('// Registers the class'):])
