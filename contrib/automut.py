#!/usr/bin/env python3
"""Search a near miss without a template: python3 contrib/automut.py <VA list file | VA> <results.jsonl> [depth 1|2]

contrib/vary.py tries the choices you write into a template; this one makes them itself. It takes each function's closest
source so far (queue/attempted/<VA>/best.cpp), or the improved source of an earlier results file (FROM=<results.jsonl>),
and compiles about a hundred small rewrites that keep its meaning: a local read through a reference or held in a one-member
struct, a parameter copied to a local, neighbouring statements or operands exchanged, int against unsigned, a loop
written as while / do, an argument through a temporary. tools/match.py's own comparison ranks them, so the LTCG, PGO and
home-slot passes count. Each function's best result is a line in <results.jsonl> (best 0 = bytes equal, "src" its source).

It claims nothing: claim a hit (claim.py --va) before you use it, check that its meaning is unchanged, then match.py
and submit.py as usual. WALK=<n> tries n random chains of two to four rewrites instead (SECS=<seconds a function at most>). Settings: LIM=<rewrites a function> (170), MSET=1|2|3|4|5|6|7|8|9|A|B|C|D|E|F|G|H|I or any of them together (which sets, 12), JOBS=<processes> (4).
"""
import subprocess,sys,os,re,json,shutil,tempfile,time,multiprocessing as mp,random
if __name__=='__main__' and len(sys.argv)<3: sys.exit(__doc__)
sys.argv[1:3]=[os.path.abspath(a) if os.path.exists(a) or a.endswith('.jsonl') else a for a in sys.argv[1:3]]
R=os.path.dirname(os.path.dirname(os.path.abspath(__file__))); sys.path.insert(0,R+'/tools'); os.chdir(R)
import common, match, consistency, headers
from common import *
SCAL=r'(?:const\s+)?(?:unsigned\s+(?:int|char|short|long\s+long|long)|(?:signed\s+)?(?:int|char|short|long\s+long|long)|float|double|bool|size_t|uint32_t|uint64_t|int32_t|int64_t|uint8_t|uint16_t|void\s*\*|(?:const\s+)?[A-Za-z_][\w:]*\s*(?:const\s*)?\*+(?:\s*const)?)'
DECL=re.compile(r'^(?P<ind>[ \t]+)(?P<ty>'+SCAL+r')\s*(?P<nm>[A-Za-z_]\w*)\s*=\s*(?P<ex>[^;{}]+);[ \t]*(?://.*)?$',re.M)
def scope_end(s,i):
    d=0
    for k in range(i,len(s)):
        if s[k]=='{': d+=1
        elif s[k]=='}':
            d-=1
            if d<0: return k
    return len(s)
def sub_name(t,n,r): return re.sub(r'(?<![\w.])(?<!->)(?<!::)'+re.escape(n)+r'\b(?!\s*\()',r,t)
def muts(s,va):
    out=[]
    add=lambda k,t: out.append((k,t)) if t!=s else None
    ds=[m for m in DECL.finditer(s) if not re.match(r'\s*(return|delete|else|goto|typedef|using|struct|extern|static)\b',m.group('ind')+m.group('ty'))]
    for q,m in enumerate(ds):
        ty,nm,ex=m.group('ty').strip(),m.group('nm'),m.group('ex')
        e=scope_end(s,m.end()); rest=s[m.end():e]
        tyv=re.sub(r'^const\s+(?=(?:unsigned|int|char|short|long|float|double|bool|size_t|u?int\d))','',ty); tyv=re.sub(r'\*\s*const$','*',tyv)
        ind=m.group('ind'); W='W_%s_%d'%(nm,q)
        head=f'{ind}struct {W} {{ {tyv} v; }}; {W} w_{nm}; w_{nm}.v = {ex};'
        add('wrap:'+nm, s[:m.start()]+head+sub_name(rest,nm,f'w_{nm}.v')+s[e:])
        add('wref:'+nm, s[:m.start()]+head+f' {tyv}& {nm} = w_{nm}.v;'+rest+s[e:])
        add('wcopy:'+nm, s[:m.start()]+head+f' {tyv} {nm} = w_{nm}.v;'+rest+s[e:])
        add('split:'+nm, s[:m.start()]+f'{ind}{tyv} {nm}; {nm} = {ex};'+rest+s[e:])
        add('copy2:'+nm, s[:m.start()]+f'{ind}{tyv} c_{nm} = {ex}; {tyv} {nm} = c_{nm};'+rest+s[e:])
        uses=len(re.findall(r'(?<![\w.])(?<!->)'+re.escape(nm)+r'\b',rest))
        if 1<=uses<=3 and not re.search(r'(?<![\w.])(?<!->)'+re.escape(nm)+r'\s*(=[^=]|\+=|-=|\+\+|--|\|=|&=)|(\+\+|--|&)\s*'+re.escape(nm)+r'\b',rest):
            add('inl:'+nm, s[:m.start()]+sub_name(rest,nm,lambda _:'('+ex+')')+s[e:])
        FL={'int':'unsigned int','unsigned int':'int','unsigned long long':'long long','long long':'unsigned long long','bool':'int'}
        if tyv in FL: add('sign:'+nm, s[:m.start()]+f'{ind}{FL[tyv]} {nm} = {ex};'+rest+s[e:])
        if tyv in ('int','unsigned int'): add('wide:'+nm, s[:m.start()]+f'{ind}{"long long" if tyv=="int" else "unsigned long long"} {nm} = {ex};'+rest+s[e:])
        if q+1<len(ds) and s[m.end():ds[q+1].start()].strip()=='' and not re.search(r'\b'+nm+r'\b',ds[q+1].group('ex')):
            n=ds[q+1]; add('swapd:'+nm, s[:m.start()]+n.group(0)+'\n'+m.group(0)+s[n.end():])
    # parameters of the target
    mk=[x for x in re.finditer(r'^\s*//\s*0x0*([0-9A-Fa-f]+)[^\n]*\n',s,re.M) if int(x.group(1),16)==va]
    if mk:
        a=mk[-1].end(); b=s.find('{',a); sig=s[a:b]
        pr=re.search(r'\((.*)\)[^)]*$',sig,re.S)
        if pr and b>0 and ';' not in sig and ':' not in s[a+pr.end():b]:
            e=scope_end(s,b+1); body=s[b+1:e]
            for p in pr.group(1).split(','):
                p=p.split('=')[0].strip(); pm=re.match(r'(.*?[\s*&])(\w+)$',p,re.S)
                if not pm or '&' in p or '(' in p: continue
                ty,nm=pm.group(1).strip(),pm.group(2)
                if not re.fullmatch(SCAL,ty): continue
                tyv=re.sub(r'^const\s+(?=(?:unsigned|int|char|short|long|float|double|bool))','',ty)
                if not re.search(r'\b'+nm+r'\b',body): continue
                add('pcopy:'+nm, s[:b+1]+f' {tyv} l_{nm} = {nm};'+sub_name(body,nm,'l_'+nm)+s[e:])
                add('pwrap:'+nm, s[:b+1]+f' struct PW_{nm} {{ {tyv} v; }}; PW_{nm} l_{nm}; l_{nm}.v = {nm};'+sub_name(body,nm,f'l_{nm}.v')+s[e:])
            # adjacent simple statements swapped
            L=body.split('\n')
            st=[i for i,x in enumerate(L) if re.fullmatch(r'\s+[^{}]*;\s*(//.*)?',x) and not re.match(r'\s*(return|break|continue|goto|case|else|for|if|while|do)\b',x)]
            for i in st:
                if i+1 in st and len(L[i])-len(L[i].lstrip())==len(L[i+1])-len(L[i+1].lstrip()):
                    M=L[:]; M[i],M[i+1]=M[i+1],M[i]; add('sw%d'%i, s[:b+1]+'\n'.join(M)+s[e:])
    # operand order
    i0=mk[-1].end() if mk else 0
    for k,x in enumerate(re.finditer(r'([\w.\->\[\]]+(?:\([^()]*\))?) (==|!=|\+|&|\||\*) ([\w.\->\[\]]+(?:\([^()]*\))?)(?=[;)\s,])',s)):
        if x.start()<i0 or k>400: continue
        if x.group(1) in ('return','const') or x.group(3) in ('const',): continue
        add('op%d'%x.start(), s[:x.start()]+f'{x.group(3)} {x.group(2)} {x.group(1)}'+s[x.end():])
    for x in re.finditer(r'([\w.\->\[\]]+) (<|>|<=|>=) ([\w.\->\[\]]+)(?=[;)\s])',s):
        if x.start()<i0: continue
        F={'<':'>','>':'<','<=':'>=','>=':'<='}[x.group(2)]
        add('cmp%d'%x.start(), s[:x.start()]+f'{x.group(3)} {F} {x.group(1)}'+s[x.end():])
    if 'std:c++17' in s: add('std14', re.sub(r'^\s*// iblis: std:c\+\+17.*\n','',s,flags=re.M))
    else: add('std17','// iblis: std:c++17\n'+s)
    if 'inline ' in s: add('finl', re.sub(r'(?<!force)(?<!no)\binline\b','__forceinline',s))
    seen=set(); r=[]
    for k,t in out:
        if t not in seen: seen.add(t); r.append((k,t))
    return r
def muts2(s,va):
    """A second set: references to locals and parameters, loop counters, argument and return temporaries, loop shapes."""
    out=[]
    add=lambda k,t: out.append((k,t)) if t!=s else None
    for q,m in enumerate(DECL.finditer(s)):
        if re.match(r'\s*(return|delete|else|goto|typedef|using|struct|extern|static)\b',m.group('ind')+m.group('ty')): continue
        ty,nm,ex=m.group('ty').strip(),m.group('nm'),m.group('ex')
        tyv=re.sub(r'^const\s+(?=(?:unsigned|int|char|short|long|float|double|bool|size_t|u?int\d))','',ty); tyv=re.sub(r'\*\s*const$','*',tyv)
        ind=m.group('ind')
        add('ref:'+nm, s[:m.start()]+f'{ind}{tyv} o_{nm} = {ex};\n{ind}{tyv}& {nm} = o_{nm};'+s[m.end():])
        if re.fullmatch(r'[\w.\->\[\]:]+',ex) and not re.fullmatch(r'[\w]+',ex): add('lref:'+nm, s[:m.start()]+f'{ind}{tyv} const& {nm} = {ex};'+s[m.end():])
        add('vol:'+nm, s[:m.start()]+f'{ind}{tyv} const {nm} = {ex};'+s[m.end():])
    mk=[x for x in re.finditer(r'^\s*//\s*0x0*([0-9A-Fa-f]+)[^\n]*\n',s,re.M) if int(x.group(1),16)==va]
    if not mk: return out
    a=mk[-1].end(); b=s.find('{',a); sig=s[a:b]; e=scope_end(s,b+1); body=s[b+1:e]
    pr=re.search(r'\((.*)\)[^)]*$',sig,re.S)
    if pr and ';' not in sig and ':' not in s[a+pr.end():b]:
        for p in pr.group(1).split(','):
            p=p.split('=')[0].strip(); pm=re.match(r'(.*?[\s*&])(\w+)$',p,re.S)
            if not pm or '&' in p or '(' in p: continue
            ty,nm=pm.group(1).strip(),pm.group(2)
            if not re.search(r'\b'+nm+r'\b',body): continue
            add('pref:'+nm, s[:b+1]+f' {ty}& l_{nm} = {nm};'+sub_name(body,nm,'l_'+nm)+s[e:])
            if re.fullmatch(SCAL,ty):
                tyv=re.sub(r'^const\s+(?=(?:unsigned|int|char|short|long|float|double|bool))','',ty)
                add('pcref:'+nm, s[:b+1]+f' {tyv} c_{nm} = {nm}; {tyv}& l_{nm} = c_{nm};'+sub_name(body,nm,'l_'+nm)+s[e:])
    # for-loop counters
    for q,m in enumerate(re.finditer(r'^([ \t]*)for \(('+SCAL+r')\s*(\w+) = ([^;,]+);',s,re.M)):
        ind,ty,nm,ex=m.groups()
        add('forref:'+nm, s[:m.start()]+f'{ind}{ty} o_{nm}{q} = {ex}; {ty}& {nm} = o_{nm}{q}; for (;'+s[m.end():]) if len(re.findall(r'for \(\s*[\w ]+\b'+nm+r' =',s))==1 else None
        FL={'int':'unsigned int','unsigned int':'int','unsigned long long':'long long','long long':'unsigned long long'}
        if ty in FL:
            for t2 in ('int','unsigned int','long long','unsigned long long'):
                if t2!=ty: add('forty%s:%s'%(t2.replace(' ','_'),nm), s[:m.start()]+f'{ind}for ({t2} {nm} = {ex};'+s[m.end():])
    for m in re.finditer(r'^([ \t]*)while \(([^\n]+)\)\n\1\{\n',s,re.M):
        k=scope_end(s,m.end()); 
        add('dow%d'%m.start(), s[:m.start()]+f'{m.group(1)}if ({m.group(2)}) do\n{m.group(1)}{{\n'+s[m.end():k+1]+f' while ({m.group(2)});'+s[k+1:])
    for m in re.finditer(r'^([ \t]*)for \(([^;\n]*);([^;\n]*);([^\n]*)\)\n\1\{\n',s,re.M):
        k=scope_end(s,m.end()); i=m.group(1)
        if 'continue' in s[m.end():k]: continue
        add('forw%d'%m.start(), s[:m.start()]+f'{i}{{ {m.group(2)}; while ({m.group(3) or 1})\n{i}{{\n'+s[m.end():k]+f'    {m.group(4)};\n{i}}} }}'+s[k+1:])
        add('ford%d'%m.start(), s[:m.start()]+f'{i}{{ {m.group(2)}; if ({m.group(3) or 1}) do\n{i}{{\n'+s[m.end():k]+f'    {m.group(4)};\n{i}}} while ({m.group(3) or 1}); }}'+s[k+1:])
    # statement-level calls: a temporary per argument; returns through a local
    for m in re.finditer(r'^([ \t]+)((?:[\w.\->:]+ = )?[\w.\->:]+)\((.*)\);[ \t]*$',s,re.M):
        if m.start()<b: continue
        args=[];d=0;cur=''
        for ch in m.group(3):
            if ch in '([{<' and ch!='<': d+=1
            elif ch in ')]}': d-=1
            if ch==',' and d==0: args.append(cur.strip()); cur=''
            else: cur+=ch
        if cur.strip(): args.append(cur.strip())
        for j,x in enumerate(args):
            if re.fullmatch(r'\w+|"[^"]*"|-?[\d.xXa-fA-F]+[fu]?',x) or x in('nullptr',): continue
            A=args[:]; A[j]='t_%d'%m.start()
            add('arg%d_%d'%(m.start(),j), s[:m.start()]+f'{m.group(1)}{{ auto t_{m.start()} = {x}; {m.group(2)}({", ".join(A)}); }}'+s[m.end():])
    for m in re.finditer(r'^([ \t]+)return ([^;\n]*[^;\w\n][^;\n]*);',s,re.M):
        if m.start()<b: continue
        add('ret%d'%m.start(), s[:m.start()]+f'{m.group(1)}{{ auto r_ = {m.group(2)}; return r_; }}'+s[m.end():])
    # if/else arms exchanged
    for m in re.finditer(r'^([ \t]*)if \(([^\n]+)\)\n\1\{\n',s,re.M):
        if m.start()<b: continue
        k=scope_end(s,m.end()); n=re.match(r'\}\n'+m.group(1)+r'else\n'+m.group(1)+r'\{\n',s[k:])
        if n:
            k2=scope_end(s,k+n.end()); add('ifx%d'%m.start(), s[:m.start()]+f'{m.group(1)}if (!({m.group(2)}))\n{m.group(1)}{{\n'+s[k+n.end():k2]+'}\n'+m.group(1)+'else\n'+m.group(1)+'{\n'+s[m.end():k]+'}'+s[k2+1:])
    for m in re.finditer(r'(\w+)\+\+(?=\))',s): add('pre%d'%m.start(), s[:m.start()]+'++'+m.group(1)+s[m.end():])
    seen=set(); r=[]
    for k,t in out:
        if t not in seen: seen.add(t); r.append((k,t))
    return r
def muts3(s,va):
    """A third set: comparison forms, if/return shapes, statements moved further, conditional expressions, compound assignments."""
    out=[]
    add=lambda k,t: out.append((k,t)) if t!=s else None
    mk=[x for x in re.finditer(r'^\s*//\s*0x0*([0-9A-Fa-f]+)[^\n]*\n',s,re.M) if int(x.group(1),16)==va]
    i0=mk[-1].end() if mk else 0
    OP=r'((?:\*|!|-)?[\w.\->\[\]]+(?:\([^()]*\))?)'
    # unsigned tests against zero and one side of an equality already excluded
    for x in re.finditer(OP+r' (==|!=) '+OP+r'(?=[;)\s,?])',s):
        a,o,c=x.groups()
        if a in('return',) : continue
        for t in ({'==':('<=','>='),'!=':('>','<')}[o]): add('ne%s%d'%(t,x.start()), s[:x.start()]+f'{a} {t} {c}'+s[x.end():])
        if o=='==': add('nlt%d'%x.start(), s[:x.start()]+f'!({c} < {a})'+s[x.end():])
    for x in re.finditer(r'(?<=[(&|] )?\bif \((!?)([\w.\->\[\]]+)\)',s):
        add('ifz%d'%x.start(), s[:x.start()]+f'if ({x.group(2)} {"<=" if x.group(1) else ">"} 0)'+s[x.end():])
        add('ifv%d'%x.start(), s[:x.start()]+f'if (auto c_ = {x.group(2)}; {x.group(1)}c_)'+s[x.end():])
    for x in re.finditer(r'\bif \(([^\n]+)\)$',s,re.M):
        if x.group(1).count('(')==x.group(1).count(')'):
            add('ifb%d'%x.start(), s[:x.start()]+f'if (const bool c_ = ({x.group(1)}); c_)'+s[x.end():])
            add('ifi%d'%x.start(), s[:x.start()]+f'if (const int c_ = ({x.group(1)}); c_)'+s[x.end():])
    # < n against <= n-1
    for x in re.finditer(r'(<=|>=|<|>) (0x[0-9a-fA-F]+|\d+)(u?)(?=[;)\s])',s):
        if x.start()<i0: continue
        n=int(x.group(2),0); o,d={'<':('<=',-1),'<=':('<',1),'>':('>=',1),'>=':('>',-1)}[x.group(1)]
        if n+d>=0: add('lim%d'%x.start(), s[:x.start()]+f'{o} {n+d}{x.group(3)}'+s[x.end():])
    # a = c ? x : y  against if/else;  return c ? x : y
    for m in re.finditer(r'^([ \t]*)([^=\n?]*?)\b([\w.\->\[\]]+) = ([^=\n?][^\n?]*?) \? ([^\n?]*?) : ([^\n?]*?);[ \t]*$',s,re.M):
        i,ty,nm,c,p,q=m.groups()
        if 'const ' in ty: ty=ty.replace('const ','') if '*' not in ty else ty
        decl=f'{i}{ty}{nm}; ' if ty.strip() else i
        add('tern%d'%m.start(), s[:m.start()]+f'{decl}if ({c}) {nm} = {p}; else {nm} = {q};'+s[m.end():])
        add('ternd%d'%m.start(), s[:m.start()]+f'{i}{ty}{nm} = {q}; if ({c}) {nm} = {p};'+s[m.end():])
        add('ternx%d'%m.start(), s[:m.start()]+f'{i}{ty}{nm} = !({c}) ? {q} : {p};'+s[m.end():])
    for m in re.finditer(r'^([ \t]*)return ([^;\n?]+?) \? ([^\n?]*?) : ([^\n?]*?);[ \t]*$',s,re.M):
        i,c,p,q=m.groups()
        add('rt%d'%m.start(), s[:m.start()]+f'{i}{{ if ({c}) return {p}; return {q}; }}'+s[m.end():])
        add('rtx%d'%m.start(), s[:m.start()]+f'{i}{{ if (!({c})) return {q}; return {p}; }}'+s[m.end():])
    for m in re.finditer(r'^([ \t]*)if \(([^\n]+)\)\n[ \t]+return ([^;\n]+);\n(?:\1else\n[ \t]*)?\s*return ([^;\n]+);',s,re.M):
        i,c,p,q=m.groups()
        add('ter%d'%m.start(), s[:m.start()]+f'{i}return ({c}) ? {p} : {q};'+s[m.end():])
        add('terx%d'%m.start(), s[:m.start()]+f'{i}{{ if (!({c})) return {q}; return {p}; }}'+s[m.end():])
    for m in re.finditer(r'^([ \t]*)return ([^;\n?]*(?: && | \|\| | == | != | < | > )[^;\n?]*);[ \t]*$',s,re.M):
        i,c=m.groups()
        add('rb%d'%m.start(), s[:m.start()]+f'{i}{{ if ({c}) return true; return false; }}'+s[m.end():])
        add('rbx%d'%m.start(), s[:m.start()]+f'{i}{{ if (!({c})) return false; return true; }}'+s[m.end():])
        add('rbt%d'%m.start(), s[:m.start()]+f'{i}return ({c}) ? 1 : 0;'+s[m.end():])
        if c.count(' && ')==1 and '||' not in c:
            a_,b_=c.split(' && '); add('rba%d'%m.start(), s[:m.start()]+f'{i}{{ if (!({a_})) return false; return {b_}; }}'+s[m.end():])
        if c.count(' || ')==1 and '&&' not in c:
            a_,b_=c.split(' || '); add('rbo%d'%m.start(), s[:m.start()]+f'{i}{{ if ({a_}) return true; return {b_}; }}'+s[m.end():])
    # if (a && b) against nested ifs
    for m in re.finditer(r'^([ \t]*)if \(([^\n|]+?) && ([^\n|]+)\)\n',s,re.M):
        a_,b_=m.group(2),m.group(3)
        if a_.count('(')==a_.count(')') and b_.count('(')==b_.count(')'):
            add('nest%d'%m.start(), s[:m.start()]+f'{m.group(1)}if ({a_}) if ({b_})\n'+s[m.end():])
            add('swand%d'%m.start(), s[:m.start()]+f'{m.group(1)}if ({b_} && {a_})\n'+s[m.end():])
    # guard returns against a block
    if mk:
        b=s.find('{',i0); e=scope_end(s,b+1)
        L=s[b+1:e].split('\n')
        st=[i for i,x in enumerate(L) if re.fullmatch(r'\s+[^{}]*;\s*(//.*)?',x) and not re.match(r'\s*(return|break|continue|goto|case|else|for|if|while|do)\b',x)
            and not (i and re.match(r'\s*(else|for|if|while)\b[^;]*$',L[i-1]))]
        ind=lambda x:len(x)-len(x.lstrip())
        S=set(st)
        for i in st:
            for d in (2,3,4,-2,-3,-4):
                j=i+d; r_=range(min(i,j),max(i,j)+1)
                if all(k in S and ind(L[k])==ind(L[i]) for k in r_):
                    M=L[:]; x=M.pop(i); M.insert(j,x); add('mv%d_%d'%(i,d), s[:b+1]+'\n'.join(M)+s[e:])
        # a statement moved over a whole if / loop block below or above it
        for i in st:
            for j in range(i+1,min(i+2,len(L))):
                if re.match(r'\s*(if|for|while)\b[^;]*$',L[j]) and ind(L[j])==ind(L[i]):
                    k=j+1
                    if k<len(L) and L[k].strip()=='{':
                        while k<len(L) and not (L[k].strip()=='}' and ind(L[k])==ind(L[i])): k+=1
                    if k<len(L):
                        M=L[:]; x=M.pop(i); M.insert(k,x); add('dn%d'%i, s[:b+1]+'\n'.join(M)+s[e:])
    for m in re.finditer(r'^([ \t]*)([\w.\->\[\]]+) ([+\-|&*])= ([^;\n]+);',s,re.M):
        if m.start()<i0: continue
        i,l,o,r_=m.groups()
        add('ca%d'%m.start(), s[:m.start()]+f'{i}{l} = {l} {o} ({r_});'+s[m.end():])
        if o in '+|&*': add('cb%d'%m.start(), s[:m.start()]+f'{i}{l} = ({r_}) {o} {l};'+s[m.end():])
    for m in re.finditer(r'^([ \t]*)([\w.\->\[\]]+) = \2 ([+\-|&]) ([^;\n]+);',s,re.M):
        add('cc%d'%m.start(), s[:m.start()]+f'{m.group(1)}{m.group(2)} {m.group(3)}= {m.group(4)};'+s[m.end():])
    for m in re.finditer(r'&([\w.\->]+)\[([^\[\]]+)\]',s):
        if m.start()>i0: add('ix%d'%m.start(), s[:m.start()]+f'({m.group(1)} + {m.group(2)})'+s[m.end():]); add('iy%d'%m.start(), s[:m.start()]+f'({m.group(2)} + {m.group(1)})'+s[m.end():])
    for m in re.finditer(r'(?<![\w&.>])([\w.\->]+)\[([^\[\]]+)\]',s):
        if m.start()>i0: add('iz%d'%m.start(), s[:m.start()]+f'(*({m.group(1)} + {m.group(2)}))'+s[m.end():])
    # directives
    for k,d in (('eh','eh:sc'),('fp','fp:fast')):
        t=f'// iblis: {d}\n'
        add('d'+k, s.replace(t,'') if t in s else t+s)
    seen=set(); r=[]
    for k,t in out:
        if t not in seen: seen.add(t); r.append((k,t))
    return r
_AT='''
template<class T, class I> __forceinline T& At1(T* p, I i) { return p[i]; }
template<class T, class I> __forceinline T& At2(I i, T* p) { return p[i]; }
template<class T, class I> __forceinline T& At3(T* const& p, const I& i) { return p[i]; }
template<class T, class I> __forceinline T& At4(T* p, I i) { return *(T*)((unsigned long long)p + i * sizeof(T)); }
template<class T, class I> __forceinline T& At5(T* p, I i) { return *(T*)(i * sizeof(T) + (unsigned long long)p); }
template<class T, class I> __forceinline T& At6(T* p, I i) { T* q = p; q += i; return *q; }
template<class T, class I> __forceinline T& At7(T* p, I i) { const unsigned long long n = i * sizeof(T); return *(T*)((char*)p + n); }
template<class T, class I> __forceinline T& At8(T* p, I i) { const long long n = (long long)i; T* const q = p; return *(n + q); }
template<class T> struct AtS { T* b; __forceinline T& operator[](unsigned long long i) const { return b[i]; } };
template<class T, class I> __forceinline T& At9(T* p, I i) { AtS<T> s = { p }; return s[i]; }
template<class T, class I> __forceinline T& AtA(T* p, I i) { AtS<T> s; s.b = p; const AtS<T>& r = s; return r[(long long)i]; }
template<class T, class I> __forceinline T& AtB(T* p, I i) { long long n = (long long)i; long long& r = n; return p[r]; }
template<class T, class I> __forceinline T& AtC(T* p, I i) { T* q = p; T*& r = q; return r[i]; }
template<class T, class I> __forceinline T& AtD(T* p, I i) { const T* q = p + i; return *(T*)q; }
template<class T, class I> __forceinline T& AtE(T* p, I i) { return *(T*)((char*)p - (-(long long)i * (long long)sizeof(T))); }
template<class T, class I> __forceinline T& AtF(T* p, I i) { union { T* q; unsigned long long n; } u; u.q = p; u.n += i * sizeof(T); return *u.q; }
template<class T, class I> __forceinline T& AtG(T* const& p, const I& i) { T* q = p; I n = i; return q[n]; }
template<class T, class I> __forceinline T& AtH(T* const& p, const I& i) { I n = i; T* q = p; return q[n]; }
template<class T, class I> struct AtP { T* b; I n; };
template<class T, class I> struct AtQ { I n; T* b; };
template<class T, class I> __forceinline T& AtI(T* p, I i) { AtP<T, I> s; s.b = p; s.n = i; const AtP<T, I>& r = s; return r.b[r.n]; }
template<class T, class I> __forceinline T& AtJ(T* p, I i) { AtQ<T, I> s; s.n = i; s.b = p; const AtQ<T, I>& r = s; return r.b[r.n]; }
template<class T, class I> __forceinline T& AtK(T* p, I i) { AtS<I> s; I n = i; s.b = &n; return p[*s.b]; }
template<class T, class I> __forceinline T& AtL(T* p, I i) { AtS<T> s; s.b = p; AtS<T>& r = s; r.b += i; return *r.b; }
template<class T, class I> __forceinline T& AtM(T* p, I i) { AtS<T> s; s.b = p; const AtS<T>& r = s; const long long n = (long long)i; const long long& k = n; return r.b[k]; }
template<class T, class I> __forceinline T& AtN(T* p, I i) { T* const* pp = &p; const I* pi = &i; return (*pp)[*pi]; }
template<class T, class I> __forceinline T& AtO(T* p, I i) { AtS<T> s; s.b = p; const AtS<T>* r = &s; return *(T*)((unsigned long long)i * sizeof(T) + (unsigned long long)r->b); }
template<class T, class I> __forceinline T& AtR(T* p, I i) { AtS<T> s; s.b = p; T*& r = s.b; return r[i]; }
'''
def muts4(s,va):
    """A fourth set: the ways to write one address (the base/index order of a load, store or lea)."""
    out=[]
    mk=[x for x in re.finditer(r'^\s*//\s*0x0*([0-9A-Fa-f]+)[^\n]*\n',s,re.M) if int(x.group(1),16)==va]
    if not mk: return out
    # the helpers go after the last #include / directive, before the first other line
    h=0
    for m in re.finditer(r'^(#[^\n]*|\s*//[^\n]*|\s*)\n',s,re.M):
        if m.start()!=h: break
        h=m.end()
    for m in re.finditer(r'^#include[^\n]*\n',s,re.M): h=max(h,m.end())
    pre=lambda t: t[:h]+_AT.lstrip('\n')+t[h:]
    sites=[]
    BAD=r'(?:return|const|case|sizeof|else|char|int|short|long|float|double|bool|void|struct|unsigned)$'
    for m in re.finditer(r'(?<![\w.>\])])((?:\w+(?:->|\.|::))*\w+)\[([^\[\]\n]+)\]',s):
        ls=s.rfind('\n',0,m.start())+1; line=s[ls:s.find('\n',m.end())]
        if re.fullmatch(r'\d+|0x[0-9A-Fa-f]+',m.group(2)) or line.lstrip().startswith(('extern','//','#')): continue
        if re.search(r'[\w*>] +\*?$',s[ls:m.start()]) and not re.search(r'\b(return|else|case)\s+\*?$',s[ls:m.start()]) and not re.search(r'[=+\-*/<>&|] \*?$',s[ls:m.start()]): continue
        sites.append((m,m.group(1),m.group(2),''))
    for m in re.finditer(r'(?<![\w.>\])])((?:\w+(?:->|\.))*\w+) \+ ((?:\w+(?:->|\.))*\w+)(?![\w.(\[]|->)',s):
        if m.start()<h or re.fullmatch(BAD,m.group(1)): continue
        ls=s.rfind('\n',0,m.start())+1
        if s[ls:m.start()].lstrip().startswith(('//','#')): continue
        if not re.fullmatch(r'\d+|0x[0-9A-Fa-f]+',m.group(2)): sites.append((m,m.group(1),m.group(2),'&'))
        if not re.fullmatch(r'\d+|0x[0-9A-Fa-f]+',m.group(1)) and re.match(r'(p|sz|str)[A-Z]|.*(->|\.)(p|sz)[A-Z]',m.group(2)): sites.append((m,m.group(2),m.group(1),'&'))
    for m in re.finditer(r'((?:static|reinterpret)_cast<[^<>()]+>\([\w.\->]+\)|\(\([\w: ]+\*+\)[\w.\->]+\))\[([^\[\]\n]+)\]',s): sites.append((m,m.group(1),m.group(2),''))
    sites=sorted((x for x in sites if x[0].start()>=h),key=lambda x:x[0].start())[-10:]
    for q,(m,p,i,a) in enumerate(sites):
        for f in '123456789ABCDEFGHIJKLMNOR':
            c=f'At2({i}, {p})' if f=='2' else f'At{f}({p}, {i})'
            out.append((f'at{f}_{q}', pre(s[:m.start()]+(f'(&{c})' if a else c)+s[m.end():])))
    ix=[x for x in sites if not x[3]]
    if len(ix)>1:
        for f in '123456789ABCDEFGHIJKLMNOR':
            t=s
            for m,p,i,a in sorted(ix,key=lambda x:-x[0].start()): t=t[:m.start()]+(f'At2({i}, {p})' if f=='2' else f'At{f}({p}, {i})')+t[m.end():]
            out.append((f'at{f}_all',pre(t)))
    return out
def muts5(s,va):
    """A fifth set: how inlined helpers take and return their values, reference-count forms, extra parameters of the target."""
    out=[]
    add=lambda k,t: out.append((k,t)) if t!=s else None
    mk=[x for x in re.finditer(r'^\s*//\s*0x0*([0-9A-Fa-f]+)[^\n]*\n',s,re.M) if int(x.group(1),16)==va]
    if not mk: return out
    t0=mk[-1].end(); tb=s.find('{',t0)
    KW=r'(?:if|for|while|switch|return|else|do|catch|sizeof)\b'
    fn=[]
    for m in re.finditer(r'^([ \t]*)((?:[\w:<>,*&~ \t]+[\s*&])?)(~?[\w:]+)\(([^(){};]*)\)((?:\s*const)?(?:\s*noexcept)?)\s*\{',s,re.M):
        if re.match(KW,m.group(3)) or re.search(r'\b(new|return|else)\s*$',m.group(2)): continue
        if m.start()<=t0+1<=m.end() or m.start()==t0: continue
        # a function with its own marker is compared: leave it alone
        if re.search(r'//\s*0x[0-9A-Fa-f]{8,}[^\n]*\n\s*$',s[max(0,m.start()-200):m.start()]): continue
        fn.append(m)
    for q,m in enumerate(fn[-14:]):
        ps=m.group(4); parts=[p for p in ps.split(',')] if ps.strip() and ps.strip()!='void' else []
        base=m.start(4); off=0; b=m.end(); e=scope_end(s,b)
        pos=[]
        for p in parts:
            pos.append((base+off,p)); off+=len(p)+1
        allr=s; rs=[]
        for j,(o,p) in enumerate(pos):
            pm=re.match(r'(\s*)(.*?[\s*&])(\w+)(\s*=.*)?$',p,re.S)
            if not pm: continue
            sp,ty,nm,df=pm.group(1),pm.group(2).rstrip(),pm.group(3),pm.group(4) or ''
            if ty.endswith('&'):
                t=re.sub(r'\s*&+$','',ty)
                if re.match(r'const\b',ty) or re.search(r'const$',t): add(f'ibv{q}_{j}', s[:o]+f'{sp}{t} {nm}{df}'+s[o+len(p):])
            else:
                cr=f'{sp}{ty} const& {nm}{df}' if ty.endswith('*') else f'{sp}const {re.sub(r"^const ","",ty)}& {nm}{df}'
                add(f'icr{q}_{j}', s[:o]+cr+s[o+len(p):]); rs.append((o,p,cr))
                add(f'icc{q}_{j}', s[:o]+cr+s[o+len(p):b]+f' {re.sub(r"^const (?!.*[*])","",ty)} v_{nm} = {nm};'+sub_name(s[b:e],nm,'v_'+nm)+s[e:])
                add(f'icp{q}_{j}', s[:b]+f' {re.sub(r"^const (?!.*[*])","",ty)} v_{nm} = {nm};'+sub_name(s[b:e],nm,'v_'+nm)+s[e:])
        if len(rs)>1:
            for o,p,cr in reversed(rs): allr=allr[:o]+cr+allr[o+len(p):]
            add(f'icra{q}',allr)
        ty=m.group(2)
        body=s[b:e]
        for r in re.finditer(r'\breturn ([^;{}]+);',body):
            if re.fullmatch(r'[\w.]+|"[^"]*"',r.group(1)): continue
            add(f'irl{q}_{r.start()}', s[:b+r.start()]+f'{{ auto r_ = {r.group(1)}; return r_; }}'+s[b+r.end():])
        core=re.sub(r'\b(static|inline|__forceinline|constexpr|virtual|friend)\b','',ty).strip()
        FL={'bool':('int','unsigned char'),'int':('unsigned int','long long','bool'),'unsigned int':('int','unsigned long long'),'unsigned long long':('long long',),'unsigned char':('int','bool'),'unsigned short':('int','unsigned int')}
        for n2 in FL.get(core,()): add(f'irt{q}_{n2.replace(" ","_")}', s[:m.start(2)]+ty.replace(core,n2)+s[m.end(2):])
        if 'inline' in ty and '__forceinline' not in ty: pass
    # reference counts
    def arg(i):
        d=0
        for k in range(i,len(s)):
            if s[k] in '([': d+=1
            elif s[k] in ')]':
                if d==0: return k
                d-=1
        return None
    site=[]
    for m in re.finditer(r'\b_Interlocked(Increment|Decrement|ExchangeAdd)\(',s):
        ls=s.rfind('\n',0,m.start())+1
        if re.match(r'\s*(extern|long|__int64|#)',s[ls:m.start()]): continue
        k=arg(m.end())
        if k is None: continue
        a=s[m.end():k]; w=m.group(1); d=1 if w=='Increment' else -1
        if w=='ExchangeAdd':
            z=re.match(r'(.*), (-?1)$',a,re.S)
            if not z: continue
            a,d=z.group(1),int(z.group(2))
        site.append((m.start(),k+1,a,d,w=='ExchangeAdd'))
    A=lambda a:f'(*(std::atomic<int>*)({a}))'
    def forms(a,d,old):
        n='1' if d>0 else '-1'; o='++' if d>0 else '--'; f='fetch_add' if d>0 else 'fetch_sub'; w='Increment' if d>0 else 'Decrement'; u='-' if d>0 else '+'; v='+' if d>0 else '-'
        if old: return [f'({A(a)}{o})',f'{A(a)}.{f}(1)',f'(_Interlocked{w}({a}) {u} 1)',f'({o}{A(a)} {u} 1)',f'({A(a)}.{f}(1, std::memory_order_relaxed))']
        return [f'({o}{A(a)})',f'({A(a)}.{f}(1) {v} 1)',f'(_InterlockedExchangeAdd({a}, {n}) {v} 1)',f'({A(a)}{o} {v} 1)',f'({A(a)}.{f}(1, std::memory_order_acq_rel) {v} 1)']
    inc=lambda t: t if '<atomic>' in t else (lambda h:t[:h]+'#include <atomic>\n#include <intrin.h>\n'+t[h:])(max([x.end() for x in re.finditer(r'\A(?:\s*//[^\n]*\n)+',t)]+[0]))
    if site:
        for f in range(5):
            t=s
            for a,b_,x,d,old in reversed(site): t=t[:a]+forms(x,d,old)[f]+t[b_:]
            t=re.sub(r'^extern "C" [^\n]*_Interlocked[^\n]*;[ \t]*\n','',t,flags=re.M)
            add(f'rca{f}',inc(t))
            if len(site)>1:
                for q,(a,b_,x,d,old) in enumerate(site[:4]): add(f'rc{f}_{q}',inc(re.sub(r'^extern "C" [^\n]*_Interlocked[^\n]*;[ \t]*\n','',s[:a]+forms(x,d,old)[f]+s[b_:],flags=re.M)))
    # old count against one / new count against zero, inside a helper or not
    for m in re.finditer(r'(\([^()\n]*(?:\([^()\n]*\)[^()\n]*)*\)) == 1(?=[;)\s])',s): add(f'r1{m.start()}', s[:m.start()]+f'{m.group(1)} - 1 == 0'+s[m.end():])
    # unread parameters the callers pass: they own home slots
    sig=re.match(r'[^{};()]*\(([^(){};]*)\)',s[t0:tb+1])
    if sig:
        k=t0+sig.end()-1; ps=sig.group(1).strip(); n=0 if ps in('','void') else ps.count(',')+1
        for x in range(1,4):
            if n+x<=5:
                ex=', '.join('long long u%d_'%(n+i) for i in range(x))
                add(f'par{x}', s[:t0+sig.start(1)]+(ps+', ' if n else '')+ex+s[k:])
    seen=set(); r=[]
    for k,t in out:
        if t not in seen: seen.add(t); r.append((k,t))
    return r
_HOLD='''
template<class T> __forceinline T Hold1(T v) { T r = v; T& q = r; return q; }
template<class T> __forceinline T Hold2(const T& v) { T r = v; const T& q = r; return q; }
template<class T> struct HoldS { T v; };
template<class T> __forceinline T Hold3(T v) { HoldS<T> s; s.v = v; const HoldS<T>& r = s; return r.v; }
template<class T> __forceinline bool Hold4(T v) { bool b = !!v; bool& q = b; return q; }
template<class T> __forceinline int Hold5(T v) { int n = (int)v; int& q = n; return q; }
'''
def muts6(s,va):
    """A sixth set: any value of the target or of an inlined helper held in a local that is read through a reference."""
    out=[]
    mk=[x for x in re.finditer(r'^\s*//\s*0x0*([0-9A-Fa-f]+)[^\n]*\n',s,re.M) if int(x.group(1),16)==va]
    if not mk: return out
    h=0
    for m in re.finditer(r'^(#[^\n]*|\s*//[^\n]*|\s*)\n',s,re.M):
        if m.start()!=h: break
        h=m.end()
    for m in re.finditer(r'^#include[^\n]*\n',s,re.M): h=max(h,m.end())
    # the function bodies: the target's, and those of helpers without a marker
    spans=[]; b=s.find('{',mk[-1].end())
    if b>0: spans.append((b,scope_end(s,b+1)))
    for m in re.finditer(r'^[^\n;{}#/]*\b(?:inline|__forceinline)\b[^;{}]*\)[^;{}]*\{',s,re.M): spans.append((m.end()-1,scope_end(s,m.end())))
    E=[]
    def ok(a): return a>=h and any(x<a<y for x,y in spans) and not s[s.rfind('\n',0,a)+1:a].lstrip().startswith(('//','#','case'))
    CH=r'(?<![\w.>&])(?<!\+\+)(?<!--)(?:\w+(?:\[[^\[\]\n]*\])?(?:->|\.))+\w+(?:\[[^\[\]\n]*\])?(?![\w.(\[]|->|\s*(?:=[^=]|[+\-*/|&^]=|<<=|>>=|\+\+|--))'
    for m in re.finditer(CH,s):
        if ok(m.start()): E.append((m.start(),m.end()))
    for m in re.finditer(r'(?<=[(!&|= ,])\((?=[^()\n]* (?:&|\+|-|\*|\||==|!=|<|>|>>|<<) )[^()\n]*\)',s):
        if ok(m.start()) and not re.search(r'\b(if|while|for|switch|sizeof)\s*$',s[max(0,m.start()-8):m.start()]): E.append((m.start(),m.end()))
    for m in re.finditer(r'\bif \(([^()\n]*(?:\([^()\n]*\)[^()\n]*)*)\)',s):
        if not ok(m.start()) or ';' in m.group(1): continue
        # the parts of the condition, and the whole
        a=m.start(1); E.append((a,m.end(1)))
        d=0; st=0; c=m.group(1); i=0
        parts=[]
        while i<len(c):
            if c[i]=='(': d+=1
            elif c[i]==')': d-=1
            elif d==0 and c[i:i+2] in('&&','||'): parts.append((st,i)); st=i+2; i+=1
            i+=1
        if parts:
            parts.append((st,len(c)))
            for x,y in parts:
                t=c[x:y]; l=len(t)-len(t.lstrip()); r=len(t.rstrip()); E.append((a+x+l,a+x+r))
    # calls whose value is used
    for m in re.finditer(r'(?<=[=(,!] )[\w:]+\([^()\n]*\)(?=[;,) ])',s):
        if ok(m.start()): E.append((m.start(),m.end()))
    seen=set()
    for q,(a,b_) in enumerate(E):
        if (a,b_) in seen or not s[a:b_].strip(): continue
        seen.add((a,b_)); x=s[a:b_]
        for f in '12345': out.append((f'hold{f}_{q}', s[:h]+_HOLD.lstrip('\n')+s[h:a]+f'Hold{f}({x})'+s[b_:]))
    return out
def muts7(s,va):
    """A seventh set: a local of eight bytes or less kept in a parameter's home slot, the parameter read or not."""
    out=[]
    mk=[x for x in re.finditer(r'^\s*//\s*0x0*([0-9A-Fa-f]+)[^\n]*\n',s,re.M) if int(x.group(1),16)==va]
    if not mk: return out
    t0=mk[-1].end(); b=s.find('{',t0); sig=re.match(r'[^{};()]*\(([^(){};]*)\)',s[t0:b+1])
    if not sig or b<0: return out
    e=scope_end(s,b+1); ps=sig.group(1).strip(); L=[] if ps in('','void') else [p.split('=')[0].strip() for p in ps.split(',')]
    L=[p for p in L if not re.fullmatch(r'long long u\d_',p)] if not re.search(r'\bu\d_\b',s[b:e]) else L; ps=', '.join(L); names=[(re.search(r'(\w+)$',p) or [''])[0] for p in L]
    k0,k1=t0+sig.start(1),t0+sig.end(1)
    LOC=re.compile(r'^([ \t]+)((?:const )?(?:unsigned |signed )?(?:long long|int|char|short|long|float|double|bool|[A-Za-z_]\w*)(?: ?\*+)?) ?(\w+)(?: = ([^;{}]+)|( ?\{[^;{}]*\}))?;[ \t]*(?://[^\n]*)?$',re.M)
    for q,m in enumerate(x for x in LOC.finditer(s,b,e)):
        ind,ty,nm,ex,br=m.groups()
        if ty in('return','goto','delete','else','using','typedef','case','break','continue'): continue
        if q>11: break
        tyv=re.sub(r'^const ','',ty) if '*' not in ty else ty
        for extra in range(0,4):
            n=len(L)+extra
            if n>4 and extra: break
            tgt=[(i,x) for i,x in enumerate(names) if x] if extra==0 else [(n-1,f'u{n-1}_')]
            for i,p in tgt:
                sg=ps if extra==0 else ', '.join([x for x in L]+[f'long long u{j}_' for j in range(len(L),n)])
                st=f'{ind}{tyv}& {nm} = *({tyv}*)&{p};'
                if ex: st+=f' {nm} = {ex};'
                elif br: st+=f' {nm} = {tyv}{br.strip()};'
                out.append((f'home{extra}_{i}:{nm}', s[:k0]+sg+s[k1:m.start()]+st+s[m.end():]))
                # the parameter kept in a local first
                if extra==0 and len(re.findall(r'\b'+p+r'\b',s[b:e]))>0:
                    pt=re.sub(r'\s*\w+$','',L[i]); body=sub_name(s[b+1:m.start()],p,'k_'+p); tail=sub_name(s[m.end():e],p,'k_'+p)
                    st2=st if not ex else st.replace(f' {nm} = {ex};',f' {nm} = {sub_name(ex,p,"k_"+p)};')
                    out.append((f'homek_{i}:{nm}', s[:b+1]+f' {pt} k_{p} = {p};'+body+st2+tail+s[e:]))
    # every address-taken local at once, each in a home of its own
    import itertools
    al=[]
    for m in LOC.finditer(s,b,e):
        ind,ty,nm,ex,br=m.groups()
        if ty not in('return','goto','delete','else','using','typedef') and re.search(r'&'+nm+r'\b',s[m.end():e]): al.append(m)
    al=al[:4]
    for k in range(2,len(al)+1):
        for sub in itertools.combinations(al,k):
            for n in range(max(k,len(L)),5):
                hs=[x or f'u{i}_' for i,x in enumerate(names)]+[f'u{j}_' for j in range(len(L),n)]
                if any(not x for x in names): continue
                sg=', '.join(list(L)+[f'long long u{j}_' for j in range(len(L),n)])
                for pm in itertools.permutations(range(n),k):
                    if n>len(L) and n-1 not in pm: continue
                    t=s[:k0]+sg+s[k1:b+1]; kept={hs[i] for i in pm if i<len(L)}
                    body=s[b+1:e]; off=b+1; pieces=[]; at=off
                    for m,i in zip(sub,pm):
                        ind,ty,nm,ex,br=m.groups(); tyv=re.sub(r'^const ','',ty) if '*' not in ty else ty
                        pieces.append(s[at:m.start()]); pieces.append(('H',f'{ind}{tyv}& {nm} = *({tyv}*)&{hs[i]};'+(f' {nm} = ' if ex else ''),(ex+';') if ex else (f' {nm} = {tyv}{br.strip()};' if br else ''))); at=m.end()
                    pieces.append(s[at:e])
                    def kp(x):
                        for p in kept: x=sub_name(x,p,'k_'+p)
                        return x
                    for p in kept: t+=f' {re.sub(r"[ ]*"+p+"$","",[x for x in L if x.endswith(p)][0])} k_{p} = {p};'
                    for x in pieces: t+=kp(x) if isinstance(x,str) else x[1]+kp(x[2])
                    out.append(('homes_%s:%s'%(''.join(map(str,pm)),'+'.join(m.group(3) for m in sub)),t+s[e:]))
                    if len(out)>420: break
    seen=set(); r=[]
    for k,t in out:
        if t not in seen: seen.add(t); r.append((k,t))
    return r
def muts8(s,va):
    """An eighth set: a member read once into a local, exchanged one-line if/else arms, range tests, scalar types of the signature, lock guards."""
    out=[]
    add=lambda k,t: out.append((k,t)) if t!=s else None
    mk=[x for x in re.finditer(r'^\s*//\s*0x0*([0-9A-Fa-f]+)[^\n]*\n',s,re.M) if int(x.group(1),16)==va]
    if not mk: return out
    t0=mk[-1].end(); b=s.find('{',t0); spans=[]
    if b>0: spans.append((b,scope_end(s,b+1)))
    for m in re.finditer(r'^[^\n;{}#/=]*\([^;{}]*\)(?:\s*const)?(?:\s*:[^{};]*)?\s*\{',s,re.M):
        if m.end()-1!=b and not re.match(r'\s*(if|for|while|switch|else|do|struct|class|union|namespace|extern)\b',m.group(0)): spans.append((m.end()-1,scope_end(s,m.end())))
    CH=re.compile(r'(?<![\w.>&])(?:\w+(?:->|\.))+\w+(?![\w(\[]|->|\.)|(?<![\w.>&:*])n[A-Z]\w*(?![\w(\[.]|->)')
    n=0
    for a,e in spans[:8]:
        body=s[a:e]; seen={}
        for m in CH.finditer(body): seen.setdefault(m.group(0),[]).append(m.start())
        for ch,ps in seen.items():
            if len(ps)<2 or n>60: continue
            # the first statement that uses it starts a line
            ls=body.rfind('\n',0,ps[0])+1
            if ls<=0: continue
            line=body[ls:body.find('\n',ls)]
            if re.match(r'\s*(case|default|else|\}|\{|#|:)',line) or re.search(re.escape(ch)+r'\s*(=[^=]|\+\+|--|[+\-|&^*]=)',line): continue
            prev=body[:ls].rstrip()
            if prev and prev[-1] not in ';{}': continue
            ind=re.match(r'\s*',line).group(0); w=re.search(r'(?:->|\.)?(?<!\w)'+re.escape(ch)+r'\s*(?:=[^=]|\+\+|--|[+\-|&^*]=)|(?:\+\+|--)'+re.escape(ch),body[ls:])
            lim=len(body) if not w else ls+w.start()
            v=f'v{n}_'; n+=1
            for f,d in (('',f'auto {v} = {ch};'),('r',f'auto {v}r = {ch}; auto& {v} = {v}r;')):
                add(f'cse{f}{n}:{ch}', s[:a]+body[:ls]+ind+d+'\n'+re.sub(r'(?<![\w.>&])'+re.escape(ch)+r'(?![\w(\[]|->|\.)',v,body[ls:lim])+body[lim:]+s[e:])
                if len(ps)>2: add(f'cseb{f}{n}:{ch}', s[:a]+body[:ls]+ind+d+'\n'+re.sub(r'(?<![\w.>&])'+re.escape(ch)+r'(?![\w(\[]|->|\.)',v,body[ls:lim],count=2)+body[lim:]+s[e:])
    # if (c) S1; else S2;
    for m in re.finditer(r'\bif \(([^\n]+?)\)(\s*)([^;{}\n]+;)(\s*)else(\s+)([^;{}\n]+;)',s):
        c,w1,x,w2,w3,y=m.groups()
        if c.count('(')!=c.count(')') or y.startswith('if'): continue
        add(f'arm{m.start()}', s[:m.start()]+f'if (!({c})){w1}{y}{w2}else{w3}{x}'+s[m.end():])
        q=re.fullmatch(r'(.*\S) (==|!=|<|>|<=|>=) (\S.*)',c)
        if q and '&&' not in c and '||' not in c: add(f'armo{m.start()}', s[:m.start()]+f'if ({q[1]} {dict(zip(["==","!=","<",">","<=",">="],["!=","==",">=","<=",">","<"]))[q[2]]} {q[3]}){w1}{y}{w2}else{w3}{x}'+s[m.end():])
        z1,z2=re.fullmatch(r'([\w.\->\[\]*]+) = (.+);',x),re.fullmatch(r'([\w.\->\[\]*]+) = (.+);',y)
        if z1 and z2 and z1[1]==z2[1]:
            add(f'arma{m.start()}', s[:m.start()]+f'{{ auto z_ = {z2[2]}; if ({c}) z_ = {z1[2]}; {z1[1]} = z_; }}'+s[m.end():])
            add(f'armb{m.start()}', s[:m.start()]+f'{z1[1]} = ({c}) ? {z1[2]} : {z2[2]};'+s[m.end():])
    # range tests
    for m in re.finditer(r"\((?:unsigned char|unsigned int|unsigned)\)\(([\w.\->]+) - ('.'|\d+)\) (<=|<|>|>=) (\d+)",s):
        x,l,o,h=m.groups(); lo=ord(l[1]) if l[0]=="'" else int(l); hi=lo+int(h)-(1 if o in('<','>=') else 0)
        add(f'rng{m.start()}', s[:m.start()]+(f'({x} >= {lo} && {x} <= {hi})' if o in('<=','<') else f'({x} < {lo} || {x} > {hi})')+s[m.end():])
    for m in re.finditer(r"([\w.\->]+) >= ('.'|\d+) && \1 <= ('.'|\d+)",s):
        x,l,h=m.groups(); g=lambda z:ord(z[1]) if z[0]=="'" else int(z)
        add(f'rnu{m.start()}', s[:m.start()]+f'(unsigned char)({x} - {g(l)}) <= {g(h)-g(l)}'+s[m.end():]); add(f'rnv{m.start()}', s[:m.start()]+f'(unsigned int)({x} - {g(l)}) <= {g(h)-g(l)}'+s[m.end():])
    # the target's own scalar types
    sig=s[t0:b]; T=['int','unsigned int','unsigned char','char','bool','long long','unsigned long long','short','unsigned short']
    G={'int':('unsigned int','long long','unsigned char','bool'),'unsigned int':('int','unsigned long long'),'unsigned char':('char','int','bool','unsigned int'),'char':('unsigned char','int'),'bool':('int','unsigned char'),'long long':('unsigned long long','int'),'unsigned long long':('long long','unsigned int'),'short':('unsigned short','int'),'unsigned short':('short','unsigned int')}
    for m in re.finditer(r'(?<![\w<])(unsigned long long|unsigned int|unsigned char|unsigned short|long long|int|char|bool|short)(?= \w+\s*[,)(])',sig):
        for x in G[m.group(1)]: add(f'sig{m.start()}_{x.replace(" ","_")}', s[:t0+m.start()]+x+s[t0+m.end():])
    # a lock taken and released by hand
    for A,R in (('AcquireSRWLockExclusive','ReleaseSRWLockExclusive'),('AcquireSRWLockShared','ReleaseSRWLockShared'),('EnterCriticalSection','LeaveCriticalSection')):
        for m in re.finditer(r'^([ \t]*)'+A+r'\(([^;\n]+)\);[ \t]*$',s,re.M):
            e=scope_end(s,m.end()); rest=s[m.end():e]; r=re.sub(r'^[ \t]*'+R+r'\('+re.escape(m.group(2))+r'\);[ \t]*\n','',rest,flags=re.M)
            if r==rest: continue
            i=m.group(1); g=f'{i}struct G_ {{ decltype({m.group(2)}) p; G_(decltype({m.group(2)}) q) : p(q) {{ {A}(p); }} ~G_() {{ {R}(p); }} }} g_({m.group(2)});'
            add(f'grd{m.start()}', s[:m.start()]+g+r+s[e:])
            r2=re.sub(r'([ \t]*)[\w ]+? (\w+) = ([^;]+);\s*return \2;',r'\1return \3;',r); add(f'grr{m.start()}', s[:m.start()]+g+r2+s[e:])
    seen=set(); r=[]
    for k,t in out:
        if t not in seen: seen.add(t); r.append((k,t))
    return r
def muts9(s,va):
    """A ninth set: the body, its tail, a loop or a block inside a lambda, or the whole body in an inlined helper of the same parameters."""
    out=[]
    add=lambda k,t: out.append((k,t)) if t!=s else None
    mk=[x for x in re.finditer(r'^\s*//\s*0x0*([0-9A-Fa-f]+)[^\n]*\n',s,re.M) if int(x.group(1),16)==va]
    if not mk: return out
    t0=mk[-1].end(); b=s.find('{',t0); e=scope_end(s,b+1); head=s[t0:b]
    m=re.match(r'\s*((?:static |inline |__declspec\(noinline\) |extern "C" )*)([\w:<>, ]+?[ *&]+)((?:\w+(?:<[^()]*?>)?::)*[~\w]+)\s*\(([^{};]*)\)\s*(const)?\s*$',head,re.S)
    if b<0 or not m or '//' in head: return out
    ret=m.group(2).strip(); body=s[b+1:e]
    if not ret or ret.split()[0] in('return','else') : return out
    # e is at the closing brace, or just behind it
    if body.rstrip().endswith('}') and s[e-1]=='}': body=s[b+1:e-1]; e-=1
    # the ends of the body's own statements
    ends=[]; d=p=0; i=0; q=None
    while i<len(body):
        c=body[i]
        if q:
            if c=='\\': i+=1
            elif c==q: q=None
        elif c in '"\'': q=c
        elif body.startswith('//',i): i=body.find('\n',i); i=len(body) if i<0 else i; continue
        elif c=='(' : p+=1
        elif c==')' : p-=1
        elif c=='{' : d+=1
        elif c=='}' :
            d-=1
            if d==0 and p==0 and not re.match(r'\s*(else|while|;|catch|\(|[\w*&]+\s*[;=])',body[i+1:]): ends.append(i+1)
        elif c==';' and d==0 and p==0 and not re.match(r'\s*else\b',body[i+1:]): ends.append(i+1)
        i+=1
    r='' if ret=='void' else 'return '
    for cp in ('&','=') if '&' not in ret else ('&',):
        for j,x in enumerate([0]+ends[:-1][:14]):
            if x and re.search(r'\b(goto|case)\b',body): continue
            if re.search(r'\bif \([^{}]*$',body[:x].rsplit('\n',1)[-1]): continue
            add(f'lam{cp}{j}', s[:b+1]+body[:x]+f'\n    // non-original: a lambda around the code; the original probably inlined a helper here\n    {r}[{cp}]() -> {ret}\n    {{'+body[x:].rstrip()+'\n    }();\n'+s[e:])
    st=[0]+ends
    # one statement (a loop, an if) or two neighbours, when nothing leaves them
    for j in range(len(st)-1):
        for w in (1,2,3):
            if j+w>=len(st) or j>14: break
            x=body[st[j]:st[j+w]]
            if re.search(r'\b(return|goto)\b',x) or not x.strip(): continue
            if re.search(r'^[ \t]*(?:const )?[A-Za-z_][\w:<>]*[ *&]+\w+(?: = [^;]+|\([^;]*\)|\[[^;]*\])?;',re.sub(r'\{.*\}','',x,flags=re.S),re.M): continue
            if re.search(r'\b(break|continue)\b',x) and not re.search(r'\b(for|while|do|switch)\b',x): continue
            add(f'blk{j}_{w}', s[:b+1]+body[:st[j]]+'\n    [&]\n    {'+x+'\n    }();'+body[st[j+w]:]+s[e:])
    # a helper of the same parameters
    ps=m.group(4).strip()
    if '::' not in m.group(3) and '(' not in ps and '<' not in ps:
        L=[] if ps in('','void') else [q.split('=')[0].strip() for q in ps.split(',')]; nm=[(re.search(r'(\w+)$',q) or [''])[0] for q in L]
        if all(nm) and all(re.search(r'[ *&]\w+$',q) for q in L):
            for k in range(2 if L else 1):
                pp=', '.join(L) if not k else ', '.join(q if '&' in q else re.sub(r'(\w+)$',r'const& \1' if '*' not in q else r'const& \1',q) for q in L)
                add(f'hlp{k}', s[:t0]+s[t0:t0]+f'{m.group(2)}{m.group(3)}({m.group(4)})\n{{\n    {r}Body_({", ".join(nm)});\n}}\n'+s[e+1:] if False else s[:mk[-1].start()]+f'\n__forceinline {ret} Body_({pp})\n{{'+body+'}\n'+s[mk[-1].start():b+1]+f'\n    {r}Body_({", ".join(nm)});\n'+s[e:])
    seen=set(); z=[]
    for k,t in out:
        if t not in seen: seen.add(t); z.append((k,t))
    return z
def muts10(s,va):
    """A tenth set: stores that must not merge (volatile, a barrier), noalias callees, inline kinds, reference or value helper parameters."""
    out=[]
    add=lambda k,t: out.append((k,t)) if t!=s else None
    ln=list(re.finditer(r'^([ \t]+)([A-Za-z_*(][^=;{}()\n]*(?:\([^()\n]*\)[^=;{}()\n]*)?) = ([^;{}\n]+);([ \t]*//.*)?$',s,re.M))
    simple=[m for m in ln if re.fullmatch(r'\*?[A-Za-z_]\w*(?:(?:->|\.)\w+|\[\w+\])*',m[2].strip()) and re.search(r'->|\.|\[|^\*',m[2].strip())]
    zero=[m for m in simple if re.fullmatch(r'0|nullptr|false|0\.0f?|NULL|0u?l?l?',m[3].strip())]
    NOTE='// non-original: a volatile store, which keeps its place and its register\n'
    def vol(m): return f'{m[1]}{NOTE}{m[1]}*(std::remove_reference_t<decltype(({m[2].strip()}))> volatile*)&{m[2].strip()} = {m[3]};'
    INC='#include <type_traits>\n'
    def put(ms,f):
        t=s
        for m in sorted(ms,key=lambda m:-m.start()): t=t[:m.start()]+f(m)+t[m.end():]
        return t
    H=lambda t: t if '<type_traits>' in t else (t if not t.startswith('// iblis') else t[:t.index('\n')+1]+INC+t[t.index('\n')+1:]) if t.startswith('// iblis') else INC+t
    for i,m in enumerate((zero+[m for m in simple if m not in zero])[:40]): add(f'vol{i}',H(put([m],vol)))
    for i in range(min(len(zero),8)):
        for j in range(i+1,min(len(zero),8)): add(f'vol{i}_{j}',H(put([zero[i],zero[j]],vol)))
    if 1<len(zero)<=12: add('volz',H(put(zero,vol)))
    # a barrier between two stores
    B='extern "C" void _ReadWriteBarrier(void);\n#pragma intrinsic(_ReadWriteBarrier)\n'
    def hb(t): return t if '_ReadWriteBarrier(void)' in t or 'intrin.h' in t or '_ReadWriteBarrier();' in s else (B+t if not t.startswith('// iblis') else t[:t.index('\n')+1]+B+t[t.index('\n')+1:])
    for i,m in enumerate(ln[:40]): add(f'bar{i}',hb(s[:m.end()]+f'\n{m[1]}_ReadWriteBarrier();   // non-original: keeps the stores around it apart'+s[m.end():]))
    # the declarations of the callees
    for i,m in enumerate(re.finditer(r'^(?!\s|extern|struct|class|typedef|static|inline|__|using|template|return|//|#)([\w:<>]+[^\n(){}=;]*\([^\n{}]*\);)(?=[ \t]*//\s*0x)',s,re.M)):
        if i<14: add(f'noal{i}',s[:m.start()]+'__declspec(noalias) '+s[m.start():])
        if i<8 and '*' in m[1].split('(')[0]: add(f'restr{i}',s[:m.start()]+'__declspec(restrict) '+s[m.start():])
    # how the helpers are inlined
    if '__forceinline' in s:
        add('fi0',s.replace('__forceinline','inline')); 
        for i,m in enumerate(re.finditer(r'__forceinline',s)):
            if i<14: add(f'fi{i+1}',s[:m.start()]+'inline'+s[m.end():])
    for i,m in enumerate(re.finditer(r'^([ \t]*)((?:static )?)inline ',s,re.M)):
        if i<14: add(f'if{i}',s[:m.start()]+m[1]+m[2]+'__forceinline '+s[m.end():])
    add('ifa',re.sub(r'^([ \t]*)((?:static )?)inline ',r'\1\2__forceinline ',s,flags=re.M))
    # helper parameters by value or by reference
    n=0
    for m in re.finditer(r'(?<=[(,] )const ('+SCAL+r'|\w+)& (\w+)(?=[,)])|(?<=\()const ('+SCAL+r'|\w+)& (\w+)(?=[,)])',s):
        if n>=14: break
        t=m[1] or m[3]; a=m[2] or m[4]
        e=s.find('\n',m.end())
        if s[s.rfind('\n',0,m.start())+1:e].rstrip().split('//')[0].rstrip().endswith(';'): continue
        add(f'byv{n}',s[:m.start()]+f'{t} {a}'+s[m.end():]); n+=1
    n=0
    for m in re.finditer(r'(?<=[(, ])('+SCAL+r') (\w+)(?=[,)])',s):
        if n>=20: break
        ls=s[s.rfind('\n',0,m.start())+1:s.find('\n',m.end())]
        if not re.match(r'\s*(?:static |friend )*(?:__forceinline|inline) ',ls): continue
        t=m[1].strip(); c=f'{t} const& {m[2]}' if t.endswith('*') else f'const {re.sub("^const ","",t)}& {m[2]}'
        add(f'byr{n}',s[:m.start()]+c+s[m.end():]); n+=1
    seen=set(); z=[]
    for k,t in out:
        if t not in seen: seen.add(t); z.append((k,t))
    return z
PUTH='''#include <xmmintrin.h>
#include <intrin.h>
// non-original: a store or load written as an intrinsic, which the compiler moves less freely than a plain one
template<unsigned long long N> struct Raw_L;
template<> struct Raw_L<1> { typedef char T; static __forceinline void Put(volatile void* p, char v) { __iso_volatile_store8((volatile char*)p, v); } static __forceinline char Get(const volatile void* p) { return __iso_volatile_load8((const volatile char*)p); } };
template<> struct Raw_L<2> { typedef short T; static __forceinline void Put(volatile void* p, short v) { __iso_volatile_store16((volatile short*)p, v); } static __forceinline short Get(const volatile void* p) { return __iso_volatile_load16((const volatile short*)p); } };
template<> struct Raw_L<4> { typedef int T; static __forceinline void Put(volatile void* p, int v) { __iso_volatile_store32((volatile int*)p, v); } static __forceinline int Get(const volatile void* p) { return __iso_volatile_load32((const volatile int*)p); } };
template<> struct Raw_L<8> { typedef __int64 T; static __forceinline void Put(volatile void* p, __int64 v) { __iso_volatile_store64((volatile __int64*)p, v); } static __forceinline __int64 Get(const volatile void* p) { return __iso_volatile_load64((const volatile __int64*)p); } };
template<class D, class V> __forceinline void Put_L(D& d, V v) { D t = (D)v; Raw_L<sizeof(D)>::Put(&d, *(typename Raw_L<sizeof(D)>::T*)&t); }
template<class V> __forceinline void Put_L(float& d, V v) { _mm_store_ss(&d, _mm_set_ss((float)v)); }
template<class D> __forceinline D Get_L(const D& d) { typename Raw_L<sizeof(D)>::T t = Raw_L<sizeof(D)>::Get(&d); return *(D*)&t; }
__forceinline float Get_L(const float& d) { return _mm_cvtss_f32(_mm_load_ss(&d)); }
'''
def muts11(s,va):
    """An eleventh set: member stores and loads as intrinsics (a store then stays in front of the read-modify-writes after it)."""
    out=[]
    add=lambda k,t: out.append((k,t)) if t!=s else None
    def H(t):
        i=0
        while re.match(r'// iblis[^\n]*\n',t[i:]): i+=re.match(r'// iblis[^\n]*\n',t[i:]).end()
        return t[:i]+PUTH+t[i:]
    L=r'\*?[A-Za-z_]\w*(?:(?:->|\.)\w+|\[\w+\])*'
    st=[m for m in re.finditer(r'^([ \t]+)([A-Za-z_*(][^=;{}()\n]*) = ([^;{}\n]+);([ \t]*//.*)?$',s,re.M) if re.fullmatch(L,m[2].strip()) and re.search(r'->|\.|\[|^\*',m[2].strip())]
    f=lambda m: f'{m[1]}Put_L({m[2].strip()}, {m[3]});'
    def put(ms):
        t=s
        for m in sorted(ms,key=lambda m:-m.start()): t=t[:m.start()]+f(m)+t[m.end():]
        return H(t)
    n=len(st)
    for i in range(min(n,40)): add(f'ps{i}',put([st[i]]))
    if 1<n<=40: add('psa',put(st))
    for i in range(min(n,24)):
        for j in range(i+1,min(n,i+5)):
            if j-i==1 or n<=10: add(f'ps{i}-{j}',put(st[i:j+1]))
            if n<=8 and j-i>1: add(f'ps{i}+{j}',put([st[i],st[j]]))
    # loads: a member read that is a whole initialiser, an argument or one side of a comparison
    ld=[m for m in re.finditer(r'(?<=[ (=!<>-])([A-Za-z_]\w*(?:->|\.)\w+(?:(?:->|\.)\w+)*)(?=[;,) ])',s) if not re.match(r'\s*(?:=(?!=)|[-+|&^*/]=|\()',s[m.end():]) and s[s.rfind('\n',0,m.start())+1:m.start()].strip()!='' and not s[s.rfind('\n',0,m.start())+1:m.start()].lstrip().startswith(('//','#','*')) and s[m.start()-1]!='&']
    for i,m in enumerate(ld[:50]): add(f'gl{i}',H(s[:m.start()]+f'Get_L({m[1]})'+s[m.end():]))
    seen=set(); z=[]
    for k,t in out:
        if t not in seen: seen.add(t); z.append((k,t))
    return z
DEADH='extern "C" void _ReadWriteBarrier(void);\n#pragma intrinsic(_ReadWriteBarrier)\n'
def muts15(s,va):
    """Set 'F': as 'C' with a false that two tests may set (`bool q = false; if (x) q = y != 0; if (q) barrier`): weight for the constant zero."""
    return muts12(s,va,True)
def muts16(s,va):
    """Set 'G': as 'C' with the test on part of the value (`if ((int)(long long)x) barrier`): for a pointer the compiler knows is not null, whose
    plain test goes away before the registers are given out."""
    return muts12(s,va,False,True)
WRAPH='''template<class T> struct One_ { T v; One_() = default; __forceinline One_(T x) : v(x) {} __forceinline operator T&() { return v; } __forceinline operator const T&() const { return v; } __forceinline T operator->() const { return v; } };
'''
def muts17(s,va):
    """Set 'H': a member taken as a struct of one member. A copy of it is then a struct copy, which the scheduler keeps in front of the address
    computations that follow (`mov eax,[a]; mov [b],eax; lea rcx,..` where the plain member's store sinks below the lea)."""
    import itertools
    i=0
    while re.match(r'[ \t]*(//[^\n]*)?\n',s[i:]): i+=re.match(r'[ \t]*(//[^\n]*)?\n',s[i:]).end()
    F=[m for m in re.finditer(r'^([ \t]+)((?:const\s+)?(?:unsigned\s+|struct\s+)?[A-Za-z_][\w:]*(?:\s+(?:long|int|char|short))*[ \t]*\**)[ \t]+([A-Za-z_]\w*)(;[ \t]*(?://[^\n]*)?)$',s,re.M) if not re.match(r'\s*(return|typedef|using|goto|extern|virtual)\b',m.group(0))]
    G=[]
    for m in F:                           # members only: the innermost open brace belongs to a struct
        d=0; j=m.start()
        while j>0:
            j-=1
            if s[j]=='}': d+=1
            elif s[j]=='{':
                if d==0: break
                d-=1
        if re.search(r'\b(struct|class|union)\b[^;{}()]*$',s[:j]): G.append(m)
    G=G[:30]; out=[]
    def put(ms):
        t=s
        for m in sorted(ms,key=lambda m:-m.start()): t=t[:m.start(2)]+'One_<'+m.group(2).strip()+'>'+t[m.end(2):]
        return t[:i]+WRAPH+t[i:]
    for m in G: out.append((f'one:{m.group(3)}',put([m])))
    for a,b in itertools.combinations(G,2):
        if len(out)>200: break
        out.append((f'one:{a.group(3)},{b.group(3)}',put([a,b])))
    return out
def muts18(s,va):
    """Set 'I': the whole body as an inline function that the function itself returns the result of. A struct result is then stored through the
    hidden pointer before the saved registers come back, where a direct return lets that store sink into the epilogue."""
    out=[]
    mk=[x for x in re.finditer(r'^\s*//\s*0x0*([0-9A-Fa-f]+)[^\n]*\n',s,re.M) if int(x.group(1),16)==va]
    if not mk: return out
    at=mk[-1].start(); a=mk[-1].end(); b=s.find('{',a); sig=s[a:b]
    pr=re.match(r'\s*((?:[\w:*&<>, ]|__declspec\(\w+\))*?[\s*&])((?:\w+::)*)(\w+)\s*\(([^()]*)\)([^()]*)$',sig,re.S)
    if not pr or b<0 or ';' in sig or ':' in pr.group(5): return out
    e=scope_end(s,b+1); ty,cl,nm,ps,tl=pr.groups(); ty=ty.strip()
    if 'static' in ty.split(): return out
    ns=[]
    for q in ([] if ps.strip() in ('','void') else ps.split(',')):
        m=re.search(r'(\w+)\s*(?:=[^,]*)?$',q)
        if not m: return out
        ns.append(m.group(1))
    base=re.sub(r'__declspec\(\w+\)|\bextern\b|"C"|__fastcall|__cdecl','',ty).strip(); void=base=='void'
    call=f'Inner_L({", ".join(ns)})'; body=s[b:e+1]
    note='// non-original split: the body as an inline function\n'
    head=''; at2=at
    if cl:
        c=[x for x in re.finditer(r'^[ \t]*(?:struct|class)\s+(?:__declspec\(\w+\)\s*)?'+re.escape(cl[:-2].split('::')[-1])+r'\b[^;{]*\{',s,re.M)]
        if not c: return out
        k=scope_end(s,c[-1].end())
        def mk1(rt): return s[:k]+f'    __forceinline {rt} Inner_L({ps}){tl.rstrip()};\n'+s[k:at]+note+f'__forceinline {rt} {cl}Inner_L({ps}){tl.rstrip()}\n{body}\n\n'+s[at:b]
    else:
        def mk1(rt): return s[:at]+note+f'__forceinline {rt} Inner_L({ps})\n{body}\n\n'+s[at:b]
    if void: out.append(('outer',mk1(base)+f'{{\n    {call};\n}}'+s[e+1:])); return out
    out.append(('outer',mk1(base)+f'{{\n    return {call};\n}}'+s[e+1:]))
    out.append(('outerv',mk1(base)+f'{{\n    {base} tResult = {call};\n    return tResult;\n}}'+s[e+1:]))
    return out
def muts12(s,va,two=False,part=False):
    """A twelfth set, 'C': uses that leave no code. `if (x) { _ReadWriteBarrier(); }` and a null pointer chosen by a test
    of x disappear, but only after the registers have been given out, so each adds weight to x (or to the constant zero)."""
    out=[]
    i=0
    while re.match(r'[ \t]*(//[^\n]*)?\n',s[i:]): i+=re.match(r'[ \t]*(//[^\n]*)?\n',s[i:]).end()
    H='' if '_ReadWriteBarrier(void)' in s or re.search(r'#include\s*<intrin',s) else DEADH
    # bodies: the target first, then every other function written in the file
    mk=[x for x in re.finditer(r'^\s*//\s*0x0*([0-9A-Fa-f]+)[^\n]*\n',s,re.M) if int(x.group(1),16)==va]
    t0=mk[-1].end() if mk else 0
    bodies=[]; k=0
    for m in re.finditer(r'\)\s*(?:const\b\s*)?(?:noexcept\b\s*)?(?:override\b\s*)?(?::[^;{}]*)?\{',s):
        b=m.end()-1
        if b<k: continue
        d=0; q=m.start()
        while q>=0:                       # the parameter list's opening bracket
            if s[q]==')': d+=1
            elif s[q]=='(':
                d-=1
                if d==0: break
            q-=1
        if re.search(r'\b(if|for|while|switch|catch|sizeof)\s*$',s[:q]) or not re.search(r'[\w>=+\-*\])]\s*$',s[:q]): continue
        e=scope_end(s,b+1); k=e; bodies.append((q,m.start(),b,e))
    bodies.sort(key=lambda x: not (x[0]>=t0))
    cap=int(os.environ.get('DEADMAX','600'))
    for n,(q,r,b,e) in enumerate(bodies):
        body=s[b+1:e]; target=q>=t0 and n==0
        pars=[re.search(r'([A-Za-z_]\w*)\s*(?:=.*)?$',a.strip()) for a in re.split(r',(?![^<>()]*[>)])',s[q+1:r]) if a.strip()]
        names=[(x.group(1),-1) for x in pars if x and x.group(1) not in('void','int','const')]
        names+=[(m[1],m.end()) for m in re.finditer(r'(?:[\w>]\s*[*&]*\s*(?:const\s+)?|[*&]\s*)\b([A-Za-z_]\w*)\s*(?:=(?!=)|;)',body) if m[1] not in('return','break','continue','else','nullptr','true','false') and not re.search(r'(?:->|\.)\s*$',body[:m.start(1)])]
        names+=[(x,-1) for x in dict.fromkeys(re.findall(r'(?<![\w.>])((?:[A-Za-z_]\w*)(?:(?:->|\.)\w+)+)(?!\s*\(|\w)',body))][:12]
        fld=[x for x in dict.fromkeys(re.findall(r'(?<![\w.>:])([pnbt][A-Z]\w*)\b(?!\s*\()',body)) if x not in {a for a,_ in names}][:8]
        names+=[(x,-1) for x in fld]
        if re.search(r'::~?\w+\s*$',s[:q]) or not target: names.append(('this',-1))
        seen=set(); nm=[]
        for x,p in names:
            if x not in seen: seen.add(x); nm.append((x,p))
        # places: the start of the body and behind each statement, not before an else and not inside brackets
        pos=[0]; d=0
        for j,c in enumerate(body):
            if c in '([': d+=1
            elif c in ')]': d-=1
            elif c in ';{}' and d==0 and not re.match(r'\s*(?:(?://[^\n]*)?\n\s*)*(?:else\b|case\b|default\b|while\s*\([^;{]*\)\s*;|[;,)=])',body[j+1:]): pos.append(j+1)
        for x,p0 in nm:
            for j in pos:
                if j<p0: continue
                at=b+1+j
                if two:
                    if target or os.environ.get('DEADZ'):
                        for y,p1 in [w for w in nm if w[0]!=x][:5]:
                            if j>=p1: out.append((f'db:{x},{y}@{n}.{j}',s[:i]+H+s[i:at]+f' {{ bool q_ = false; if ({x}) q_ = ({y}) != 0; if (q_) {{ _ReadWriteBarrier(); }} }}'+s[at:]))
                    continue
                if part: out.append((f'di:{x}@{n}.{j}',s[:i]+H+s[i:at]+f' if ((int)(long long)({x})) {{ _ReadWriteBarrier(); }}'+s[at:])); continue
                F=[('u',f' if ({x}) {{ _ReadWriteBarrier(); }}')]
                if target or os.environ.get('DEADZ'): F.append(('z',f' {{ void* q_; if ({x}) q_ = 0; else q_ = (void*)({x}); if (q_) {{ _ReadWriteBarrier(); }} }}'))
                for t,c in F: out.append((f'd{t}:{x}@{n}.{j}',s[:i]+H+s[i:at]+c+s[at:]))
        if len(out)>cap: break
    return out
_LOAD='''
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// non-original: an atomic load between the barriers of its header
template<class T> __forceinline T LoadB(const T& r) { _ReadWriteBarrier(); const T n = r; _ReadWriteBarrier(); return n; }
'''
def muts13(s,va):
    """A thirteenth set (D): __declspec(noalias) on the callees (LTCG saw that they keep no pointer), restrict on what returns a pointer, atomic loads between barriers."""
    import itertools
    out=[]
    mk=[x for x in re.finditer(r'^\s*//\s*0x0*([0-9A-Fa-f]+)[^\n]*\n',s,re.M) if int(x.group(1),16)==va]
    if not mk: return out
    D=[]; P=[]
    for m in re.finditer(r'^([ \t]*(?:extern "C" )?(?:static |inline )*)([^\n;{}()/#]*?[\s*&~:])?(~?[\w:]+)\(([^\n;{}]*)\)[^\n;{}]*;[ \t]*//[ \t]*0x[0-9A-Fa-f]{8,}',s,re.M):
        t=(m.group(2) or '')
        if re.search(r'\b(virtual|dllimport|noalias|return|friend|typedef|using|new)\b',m.group(0)[:m.start(4)-m.start()]): continue
        D.append(m.end(1))
        if t.rstrip().endswith('*'): P.append(m.end(1))
    D=D[:12]
    def put(t,ps,w):
        for a in sorted(ps,reverse=True): t=t[:a]+w+t[a:]
        return t
    NA='__declspec(noalias) '; n=len(D)
    if n<=4: sub=[c for k in range(1,n+1) for c in itertools.combinations(range(n),k)]
    else: sub=[tuple(range(n))]+[(i,) for i in range(n)]+[tuple(j for j in range(n) if j!=i) for i in range(n)]
    for c in sub: out.append(('na'+'_'.join(map(str,c)) if len(c)<n else 'naall',put(s,[D[i] for i in c],NA)))
    for i,a in enumerate(P[:5]): out.append((f'rs{i}',put(s,[a],'__declspec(restrict) ')))
    if P: out.append(('rsall',put(put(s,P,'__declspec(restrict) '),[],'')))
    # one-byte or flag members read as atomics, alone and with every callee noalias
    h=0
    for m in re.finditer(r'^(#[^\n]*|\s*//[^\n]*|\s*)\n',s,re.M):
        if m.start()!=h: break
        h=m.end()
    for m in re.finditer(r'^#include[^\n]*\n',s,re.M): h=max(h,m.end())
    b=s.find('{',mk[-1].end()); L=[]
    for m in re.finditer(r'(?<![\w.>&*])(?:\w+(?:->|\.))+\w+(?= (?:==|!=|<|>|<=|>=) |\)|;| &&| \|\|)',s):
        ls=s.rfind('\n',0,m.start())+1
        if m.start()<h or s[ls:m.start()].lstrip().startswith(('//','extern')) or re.match(r'\s*[\w.\->]+;$',s[ls:s.find('\n',m.end())]): continue
        L.append(m)
    pre=lambda t:t[:h]+(_LOAD if '_ReadWriteBarrier();' not in t.split('LoadB')[0] else '\n'+_LOAD.split('\n',3)[3])+t[h:]
    for q,m in enumerate(L[:10]):
        t=s[:m.start()]+f'LoadB({m.group(0)})'+s[m.end():]
        out.append((f'ld{q}',pre(t)))
        if D:
            E=[a+(7 if a>m.start() else 0) for a in D]
            out.append((f'ldna{q}',pre(put(t,[a for a in E],NA))))
    seen=set(); r=[]
    for k,t in out:
        if t not in seen: seen.add(t); r.append((k,t))
    return r
def muts14(s,va):
    """A fourteenth set (E): a parameter taken as a one-member struct by value (a handle, a capture); it changes which of two parameters gets rbx."""
    import itertools
    out=[]
    mk=[x for x in re.finditer(r'^\s*//\s*0x0*([0-9A-Fa-f]+)[^\n]*\n',s,re.M) if int(x.group(1),16)==va]
    if not mk: return out
    a=mk[-1].end(); b=s.find('{',a); sig=s[a:b]
    pr=re.search(r'([\w:~]+)\s*\(([^()]*)\)[^()]*$',sig,re.S)
    if not pr or b<0 or ';' in sig or ':' in s[a+pr.end(2):b]: return out
    e=scope_end(s,b+1); name=pr.group(1); short=name.split('::')[-1]; ps=pr.group(2).split(','); at=mk[-1].start()
    if '::' in name:
        c=re.search(r'^[ \t]*(?:template[^\n]*\n\s*)?(?:struct|class)\s+(?:__declspec\(\w+\)\s*)?'+re.escape(name.split('::')[-2])+r'\b[^;{]*\{',s,re.M)
        if not c: return out
        at=c.start()
    can=[]
    for i,p in enumerate(ps):
        q=p.split('=')[0].strip(); pm=re.match(r'(.*?[\s*&])(\w+)$',q,re.S)
        if pm and '&' not in q and '[' not in q and re.fullmatch(SCAL+r'|(?:struct\s+)?[A-Za-z_][\w:]*\s*\*+',pm.group(1).strip()): can.append((i,pm.group(1).strip(),pm.group(2)))
    def go(sel,how):
        body=s[b+1:e]; np=ps[:]; S=''; ty={}
        for i,t,n in sel:
            tv=re.sub(r'\*\s*const$','*',t); tv=re.sub(r'^const\s+(?=(?:unsigned|signed|int|char|short|long|float|double|bool)\b(?![^*]*\*))','',tv)
            W=f'Arg{i}_L'; bt=re.match(r'(?:const\s+)?([A-Z_a-z]\w*)\s*\*',tv)
            if bt and '::' in name and not re.match(r'(void|char|int|short|long|unsigned|signed|float|double|bool|struct|class|const|size_t|u?int\d+_t)$',bt.group(1)): tv=re.sub(r'\b'+bt.group(1)+r'\b','struct '+bt.group(1),tv,1)
            S+=f'struct {W} {{ {tv} v; }};   // non-original wrapper of one argument\n'; ty[i]=W
            np[i]=(' ' if i else '')+f'{W} a{i}_L'
            if how=='v': body=sub_name(body,n,f'a{i}_L.v')
            elif how=='c': body=f' {tv} {n} = a{i}_L.v;'+body
            else: body=f' {tv}& {n} = a{i}_L.v;'+body
        t=s[:a]+sig[:pr.start(2)]+','.join(np)+sig[pr.end(2):]+'{'+body+s[e:]
        def decl(m):
            q=m.group(2).split(',')
            if len(q)!=len(ps): return m.group(0)
            for i in ty: q[i]=(' ' if i else '')+ty[i]
            return m.group(1)+','.join(q)+m.group(3)
        h=re.sub(r'(^[ \t]+(?:[\w:*&<> ]|__declspec\(\w+\))*?[\s*&]'+re.escape(short)+r'\s*\()([^()\n]*)(\)\s*(?:const\s*)?;)',decl,t[at:mk[-1].start()],flags=re.M) if '::' in name else t[at:mk[-1].start()]
        return t[:at]+S+h+t[mk[-1].start():]
    sels=[[c] for c in can]+([can] if len(can)>1 else [])
    for c in sels:
        for h in 'vcr': out.append((f'arg{"_".join(str(i) for i,_,_ in c)}{h}',go(c,h)))
    return out
_muts1=muts
def muts(s,va):
    m=os.environ.get('MSET','12')
    return [x for k,f in (('1',_muts1),('2',muts2),('3',muts3),('4',muts4),('5',muts5),('6',muts6),('7',muts7),('8',muts8),('9',muts9),('A',muts10),('B',muts11),('C',muts12),('D',muts13),('E',muts14),('F',muts15),('G',muts16),('H',muts17),('I',muts18)) if k in m for x in f(s,va)]
TMP=os.path.join(tempfile.gettempdir(),'iblis_automut')
_img=None
def judge(va,f):
    global _img
    if _img is None: _img=Image(settings()['image'])
    try: res=match.run_build(va,f,_img,False,'unit')
    except Exception as e: return ('EXC',99999,repr(e)[:100])
    if res['status'] in ('EQUAL','INCONSISTENT'): return ('EQUAL',0,'')
    d=match.distance(res)
    p=(res['problems'] or [''])[0]
    if d is None and ('is marked' in p and 'but the original uses' in p or 'would sit at' in p): d=900   # the size is right, an address is not yet
    return (res['status'],d if d is not None else 99999,p[:150])
_cu=common.compile_unit
# the judge reads the function list and the runtime names again for every compare: once a process is enough here
_fn=functions()
common.functions=match.functions=lambda: _fn
class _Json:
    kept={}
    def __getattr__(self,n): return getattr(json,n)
    def load(self,f):
        if f.name not in self.kept: self.kept[f.name]=json.load(f)
        return self.kept[f.name]
match.json=_Json()
# some rewrites (an infinite loop, say) send the compiler into one too: give each start of it a minute
class _Sub:
    def __getattr__(self,n): return getattr(subprocess,n)
    def run(self,cmd,**k):
        try: return subprocess.run(cmd,timeout=60,**k)
        except subprocess.TimeoutExpired: return subprocess.CompletedProcess(cmd,1)
common.subprocess=_Sub()
def layout(s):
    """one statement a line, as the rewrites expect it (FMT=1; needs clang-format)"""
    r=subprocess.run(['clang-format','--style={BasedOnStyle: LLVM, IndentWidth: 4, BreakBeforeBraces: Allman, ColumnLimit: 0, SortIncludes: Never, PointerAlignment: Left, AllowShortFunctionsOnASingleLine: None, AllowShortIfStatementsOnASingleLine: Never, AllowShortLoopsOnASingleLine: false, AllowShortBlocksOnASingleLine: Never, ReflowComments: false}'],input=s,capture_output=True,text=True)
    return r.stdout if r.returncode==0 and r.stdout.strip() else s
def one(a):
    va,src,limit,depth=a; t0=time.time()
    if os.environ.get('FMT'): src=layout(src)
    D=tempfile.mkdtemp(prefix='mut_%s_'%va[-9:],dir=TMP)
    consistency.check=lambda *x,**k: []; headers.probe=lambda *x,**k: []
    pre={}
    def cu(s,o,extra=()):
        if s in pre: 
            if pre[s] is None: return False,'error: did not compile'
            if pre[s]!=o: shutil.copy(pre[s],o)
            return True,''
        return _cu(s,o,extra)
    match.compile_unit=cu
    # run_build deletes <name>.obj before compiling: keep the batch objects under another name
    def ev(items,tag):
        fs=[]
        for i,(k,t) in enumerate(items):
            f=f'{D}/{tag}{i}.cpp'; open(f,'w').write(t); fs.append(f)
        done={}
        for j in range(0,len(fs),25): done.update(compile_units(fs[j:j+25]))
        res=[]
        for (k,t),f in zip(items,fs):
            o=done.get(f)
            if o: os.rename(o,o+'.x'); pre[f]=o+'.x'
            else: res.append((99999,k,t,'nocompile')); continue
            st,d,p=judge(va,f); res.append((d,k,t,st+' '+p))
        return res
    try:
        b=ev([('base',src)],'b')[0]
        if os.environ.get('WALK'):
            # WALK=n: n random chains of two to four rewrites, going on from the best one found so far
            rnd=random.Random(va); best=b; n=0; tried=set(); cur=src; stop=time.time()+float(os.environ.get('SECS','600'))
            while n<int(os.environ['WALK']) and best[0]>0 and time.time()<stop:
                items=[]; miss=0
                while len(items)<50 and miss<200:
                    t=cur; ks=[]
                    for _ in range(rnd.choice((2,2,3,4))):
                        M=muts(t,int(va,16))
                        # each kind of rewrite gets the same chance, however many places it applies to
                        kinds={}
                        for k,x in M: kinds.setdefault(re.match(r'[a-z]+',k)[0],[]).append((k,x))
                        if not kinds: break
                        k,t=rnd.choice(kinds[rnd.choice(sorted(kinds))]); ks.append(k)
                    if t in tried or t==cur: miss+=1; continue
                    tried.add(t); items.append(('+'.join(ks),t))
                if not items: break
                r=ev(items,'w%d_'%n); n+=len(items); r.sort(key=lambda x:x[0])
                for q in list(pre): pre.pop(q)
                if r[0][0]<best[0]: best=(r[0][0],(best[1]+'+' if best is not b else '')+r[0][1],r[0][2],r[0][3]); cur=best[2]
            shutil.rmtree(D,ignore_errors=True)
            return dict(va=va,base=b[0],best=best[0],how=best[1],n=n,t=round(time.time()-t0,1),src=best[2] if best[0]<b[0] else None,msg=best[3])
        M=muts(src,int(va,16))
        random.seed(1)
        if len(M)>limit: M=random.sample(M,limit)
        r=ev(M,'m'); r.sort(key=lambda x:x[0]); best=r[0] if r else b
        n=len(r)
        if best[0]>0 and depth>1:
            pool=[x for x in r if x[0]<b[0]][:4] or [x for x in r if x[0]==b[0] and x[1].split(':')[0] in('wrap','wref','pwrap')][:3]
            for x in pool:
                M2=[(x[1]+'+'+k,t) for k,t in muts(x[2],int(va,16))]
                if len(M2)>limit: M2=random.sample(M2,limit)
                r2=ev(M2,'n%d_'%pool.index(x)); n+=len(r2); r2.sort(key=lambda y:y[0])
                if r2 and r2[0][0]<best[0]: best=r2[0]
                if best[0]==0: break
        shutil.rmtree(D,ignore_errors=True)
        return dict(va=va,base=b[0],best=best[0],how=best[1],n=n,t=round(time.time()-t0,1),src=best[2] if best[0]<b[0] else None,msg=best[3])
    except Exception as e:
        return dict(va=va,base=None,best=None,how='EXC '+repr(e)[:150],n=0,t=0,src=None,msg='')
if __name__=='__main__':
    os.makedirs(TMP,exist_ok=True)
    vas=[l.split()[0].upper().replace('0X','').lstrip('0') for l in (open(sys.argv[1]) if os.path.exists(sys.argv[1]) else [sys.argv[1]]) if l.strip()]; out=sys.argv[2]; depth=int(sys.argv[3]) if len(sys.argv)>3 else 1
    have={json.loads(l)['va'] for l in open(out)} if os.path.exists(out) else set()
    prev={r['va']:r['src'] for r in map(json.loads,open(os.environ['FROM'])) if r.get('src') and r['best']} if os.environ.get('FROM') else {}
    jobs=[]
    for v in vas:
        if v in have: continue
        p=f'{R}/queue/attempted/{v}/best.cpp'
        if v in prev or os.path.exists(p): jobs.append((va_key('0x'+v),prev.get(v) or open(p,errors='replace').read(),int(os.environ.get('LIM','170')),depth))
    with mp.Pool(int(os.environ.get('JOBS','4'))) as P, open(out,'a') as o:
        for r in P.imap_unordered(one,jobs):
            r['va']=short(r['va']); o.write(json.dumps(r)+'\n'); o.flush()
            if r['best'] is not None and (r['best']==0 or (r['base'] and r['best']<r['base'])): print(r['va'],r['base'],'->',r['best'],r['how'],r['n'],r['t'],flush=True)
