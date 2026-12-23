import random,re
import tree_sitter,tree_sitter_cpp
P=tree_sitter.Parser(tree_sitter.Language(tree_sitter_cpp.language()))
def walk(n):
    yield n
    for c in n.children: yield from walk(c)
STM={'expression_statement','declaration','if_statement','for_statement','while_statement','do_statement','return_statement','compound_statement'}
class Src:
    def __init__(s,text):
        s.b=text.encode(); s.t=P.parse(s.b); s.text=text
        s.fns=[n for n in walk(s.t.root_node) if n.type=='function_definition' and n.child_by_field_name('body')]
        s.nodes=[]
        for f in s.fns: s.nodes+=[x for x in walk(f)]
        s.structs=[n for n in walk(s.t.root_node) if n.type in('struct_specifier','class_specifier') and n.child_by_field_name('body')]
    def tx(s,n): return s.b[n.start_byte:n.end_byte].decode()
def apply(s,edits):
    b=s.b
    for a,e,r in sorted(edits,key=lambda x:-x[0]): b=b[:a]+r.encode()+b[e:]
    return b.decode()
MU={}
def mu(w):
    def d(f): MU[f.__name__]=(w,f); return f
    return d
def pick(L): return random.choice(L) if L else None
def stmts(s):
    out=[]
    for n in s.nodes:
        if n.type=='compound_statement':
            c=[x for x in n.children if x.type in STM]
            if len(c)>1: out.append(c)
    return out
@mu(10)
def swap_stmt(s):
    c=pick(stmts(s)); 
    if not c: return
    i=random.randrange(len(c)-1); a,b=c[i],c[i+1]
    if 'return' in s.tx(a)[:7]: return
    return [(a.start_byte,a.end_byte,s.tx(b)),(b.start_byte,b.end_byte,s.tx(a))]
@mu(6)
def move_stmt(s):
    c=pick(stmts(s)); 
    if not c or len(c)<3: return
    i,j=random.sample(range(len(c)),2); x=c[i]
    if s.tx(x).startswith('return'): return
    t=s.tx(x)
    return [(x.start_byte,x.end_byte,''),(c[j].start_byte,c[j].start_byte,t+'\n')] if j<i else [(x.start_byte,x.end_byte,''),(c[j].end_byte,c[j].end_byte,'\n'+t)]
FL={'<':'>','>':'<','<=':'>=','>=':'<='}
@mu(5)
def commute(s):
    n=pick([n for n in s.nodes if n.type=='binary_expression' and s.tx(n.child_by_field_name('operator')) in('+','*','&','|','^','==','!=','<','>','<=','>=')])
    if not n: return
    l,o,r=(n.child_by_field_name(k) for k in('left','operator','right')); op=s.tx(o)
    return [(l.start_byte,l.end_byte,s.tx(r) if r.type not in('binary_expression','conditional_expression') else '('+s.tx(r)+')'),(o.start_byte,o.end_byte,FL.get(op,op)),(r.start_byte,r.end_byte,s.tx(l) if l.type!='binary_expression' else '('+s.tx(l)+')')]
def neg(t):
    t=t.strip()
    m=re.fullmatch(r'!\(?([\w>.\-\[\]]+)\)?',t)
    if m: return m[1]
    for a,b in (('==','!='),('!=','=='),('>=','<'),('<=','>')):
        if t.count(a)==1 and '&&' not in t and '||' not in t: return t.replace(a,b)
    m=re.fullmatch(r'([^<>&|]+[^<>&|\-]) ([<>]) ([^<>&|]+)',t)
    if m: return m[1]+(' >= ' if m[2]=='<' else ' <= ')+m[3]
    return '!('+t+')'
def ifs(s): return [n for n in s.nodes if n.type=='if_statement']
def parts(n):
    c=n.child_by_field_name('condition'); a=n.child_by_field_name('consequence'); e=n.child_by_field_name('alternative')
    if e is not None and e.type=='else_clause': e=e.children[-1]
    return c,a,e
@mu(4)
def if_flip(s):
    n=pick([x for x in ifs(s) if parts(x)[2] is not None])
    if not n: return
    c,a,e=parts(n); ct=s.tx(c)[1:-1]
    return [(n.start_byte,n.end_byte,'if (%s) %s else %s'%(neg(ct),blk(s.tx(e)),blk(s.tx(a))))]
def blk(t): return t if t.startswith('{') else '{ '+t+' }'
@mu(4)
def early_ret(s):
    # if (c) { A } return r;  ->  if (!c) return r; A; return r;
    L=[]
    for c in stmts(s):
        for i in range(len(c)-1):
            if c[i].type=='if_statement' and parts(c[i])[2] is None and c[i+1].type=='return_statement': L.append((c[i],c[i+1]))
    p=pick(L)
    if not p: return
    a,r=p; c,b,_=parts(a); bt=s.tx(b); bt=bt[1:-1] if bt.startswith('{') else bt
    if re.search(r'return[^;]*;\s*$',bt): # if(c){..return x;} return r; -> if(!c) return r; ...
        return [(a.start_byte,r.end_byte,'if (%s) %s %s'%(neg(s.tx(c)[1:-1]),s.tx(r),bt))]
    return [(a.start_byte,r.end_byte,'if (%s) %s %s %s'%(neg(s.tx(c)[1:-1]),s.tx(r),bt,s.tx(r)))]
@mu(3)
def ret_nest(s):
    # if (c) return r; REST  -> if (!c) { REST } return r;
    L=[]
    for c in stmts(s):
        for i in range(len(c)-1):
            if c[i].type=='if_statement' and parts(c[i])[2] is None and re.fullmatch(r'\{?\s*return[^;]*;\s*\}?',s.tx(parts(c[i])[1])): L.append((c,i))
    p=pick(L)
    if not p: return
    c,i=p; k,b,_=parts(c[i]); r=s.tx(b).strip('{} \n'); rest=s.b[c[i].end_byte:c[-1].end_byte].decode()
    return [(c[i].start_byte,c[-1].end_byte,'if (%s) { %s } %s'%(neg(s.tx(k)[1:-1]),rest,r))]
@mu(3)
def ternary_if(s):
    n=pick([n for n in s.nodes if n.type in('return_statement','expression_statement') and any(x.type=='conditional_expression' for x in walk(n))])
    if not n: return
    x=[x for x in walk(n) if x.type=='conditional_expression'][0]
    c,a,b=(x.child_by_field_name(k) for k in('condition','consequence','alternative')); t=s.tx(n); o=x.start_byte-n.start_byte; e=x.end_byte-n.start_byte
    return [(n.start_byte,n.end_byte,'if (%s) { %s } else { %s }'%(s.tx(c),t[:o]+s.tx(a)+t[e:],t[:o]+s.tx(b)+t[e:]))]
@mu(2)
def if_ternary(s):
    L=[]
    for n in ifs(s):
        c,a,e=parts(n)
        if e is None: continue
        m1=re.fullmatch(r'\{?\s*([^;{}=]+?) = ([^;{}]+);\s*\}?',s.tx(a)); m2=re.fullmatch(r'\{?\s*([^;{}=]+?) = ([^;{}]+);\s*\}?',s.tx(e))
        if m1 and m2 and m1[1]==m2[1]: L.append((n,'%s = %s ? %s : %s;'%(m1[1],s.tx(c)[1:-1],m1[2],m2[2])))
        m1=re.fullmatch(r'\{?\s*return ([^;{}]+);\s*\}?',s.tx(a)); m2=re.fullmatch(r'\{?\s*return ([^;{}]+);\s*\}?',s.tx(e))
        if m1 and m2: L.append((n,'return %s ? %s : %s;'%(s.tx(c)[1:-1],m1[1],m2[1])))
    p=pick(L)
    return p and [(p[0].start_byte,p[0].end_byte,p[1])]
CNT=[0]
EXP={'field_expression','call_expression','subscript_expression','binary_expression','pointer_expression','cast_expression'}
@mu(12)
def temp(s):
    L=[]
    for n in s.nodes:
        if n.type in EXP:
            q=n; inlam=False
            while q.parent is not None and q.type not in STM: q=q.parent
            if q.type in('expression_statement','declaration','return_statement') and q.parent is not None and q.parent.type=='compound_statement': L.append((n,q))
            elif q.type=='if_statement' and q.parent is not None and q.parent.type=='compound_statement': L.append((n,q))
    p=pick(L)
    if not p: return
    n,q=p; par=n.parent
    if par.type=='assignment_expression' and par.child_by_field_name('left')==n: return
    if par.type=='update_expression' or (par.type=='pointer_expression' and s.tx(par).startswith('&')): return
    if par.type=='call_expression' and par.child_by_field_name('function')==n: return
    if par.type=='expression_statement': return
    CNT[0]+=1; v='t%d_%d'%(CNT[0]%997,random.randrange(99)); 
    return [(q.start_byte,q.start_byte,'auto %s = %s;\n'%(v,s.tx(n))),(n.start_byte,n.end_byte,v)]
def decls(s):
    out=[]
    for n in s.nodes:
        if n.type=='declaration' and n.parent.type=='compound_statement':
            d=[x for x in n.children if x.type=='init_declarator']
            if len(d)==1 and ',' not in [s.tx(x) for x in n.children]:
                nm=d[0].child_by_field_name('declarator'); val=d[0].child_by_field_name('value')
                if val is None: continue
                while nm.type in('pointer_declarator','reference_declarator'): nm=nm.children[-1]
                if nm.type=='identifier' and val.type!='argument_list' and val.type!='initializer_list': out.append((n,nm,val,d[0]))
    return out
@mu(9)
def inline_var(s):
    p=pick(decls(s))
    if not p: return
    n,nm,val,_=p; name=s.tx(nm); scope=n.parent
    uses=[x for x in walk(scope) if x.type=='identifier' and s.tx(x)==name and x.start_byte>n.end_byte]
    if not uses or len(uses)>4: return
    for u in uses:
        if u.parent.type in('assignment_expression','update_expression') and (u.parent.child_by_field_name('left')==u or u.parent.type=='update_expression'): 
            return
        if u.parent.type=='pointer_expression' and s.tx(u.parent).startswith('&'): return
    if len(uses)>1 and random.random()<0.5: # only replace one use, keep var
        u=pick(uses); return [(u.start_byte,u.end_byte,'('+s.tx(val)+')')]
    v=s.tx(val); v=v if val.type in('identifier','field_expression','call_expression','subscript_expression','number_literal') else '('+v+')'
    return [(n.start_byte,n.end_byte,'')]+[(u.start_byte,u.end_byte,v) for u in uses]
@mu(3)
def split_decl(s):
    p=pick(decls(s))
    if not p: return
    n,nm,val,d=p; dt=s.tx(d.child_by_field_name('declarator')); ty=s.b[n.start_byte:d.start_byte].decode()
    if '&' in dt or 'const ' in ty and '*' not in dt or 'auto' in ty: return
    body=n.parent
    f=[x for x in body.children if x.type in STM]
    at=f[0].start_byte if random.random()<0.5 else n.start_byte
    return [(at,at,'%s%s;\n'%(ty,dt)),(n.start_byte,n.end_byte,'%s = %s;'%(s.tx(nm),s.tx(val)))] if at!=n.start_byte else [(n.start_byte,n.end_byte,'%s%s;\n%s = %s;'%(ty,dt,s.tx(nm),s.tx(val)))]
TY=[('int',['unsigned int','long long','short']),('unsigned int',['int','unsigned long long','unsigned short']),('unsigned long long',['long long','unsigned int','int']),('long long',['unsigned long long','int']),
    ('bool',['unsigned char','int','char']),('unsigned char',['bool','char','signed char','int']),('char',['unsigned char','bool','int']),('short',['unsigned short','int']),('unsigned short',['short','int','unsigned int']),('__int64',['unsigned long long'])]
TYD=dict(TY)
@mu(7)
def type_local(s):
    L=[]
    for n in s.nodes:
        if n.type=='declaration' and n.parent.type=='compound_statement':   # local variables only (verifier, 2026-12-22)
            t=n.child_by_field_name('type'); d=n.child_by_field_name('declarator')
            if t is not None and s.tx(t) in TYD and d is not None and d.type in('init_declarator','identifier') : L.append(t)
        if n.type=='cast_expression':
            t=n.child_by_field_name('type'); 
            if t is not None and s.tx(t) in TYD: L.append(t)
    t=pick(L)
    return t and [(t.start_byte,t.end_byte,random.choice(TYD[s.tx(t)]))]
# off (verifier, 2026-12-22)
def type_ret(s):
    L=[f.child_by_field_name('type') for f in s.fns]; L=[t for t in L if t is not None and s.tx(t) in TYD]; t=pick(L)
    return t and [(t.start_byte,t.end_byte,random.choice(TYD[s.tx(t)]))]
SGN={'int':'unsigned int','unsigned int':'int','long long':'unsigned long long','unsigned long long':'long long','char':'unsigned char','unsigned char':'bool','bool':'unsigned char','short':'unsigned short','unsigned short':'short','float':'int'}
# off (verifier, 2026-12-22)
def type_field(s):
    L=[]
    for st in s.structs:
        for n in st.child_by_field_name('body').children:
            if n.type=='field_declaration':
                t=n.child_by_field_name('type'); d=n.child_by_field_name('declarator')
                if t is not None and s.tx(t) in SGN and d is not None and d.type=='field_identifier': L.append(t)
    t=pick(L)
    return t and [(t.start_byte,t.end_byte,SGN[s.tx(t)])]
@mu(4)
def nulltest(s):
    L=[]
    for n in s.nodes:
        if n.type=='binary_expression' and re.fullmatch(r'.+ (==|!=) (0|nullptr|NULL)',s.tx(n),re.S):
            l=s.tx(n.child_by_field_name('left')); op=s.tx(n.child_by_field_name('operator')); L.append((n,('!' if op=='==' else '')+('('+l+')' if '=' in l or ' ' in l else l)))
        if n.type=='unary_expression' and s.tx(n).startswith('!'): L.append((n,s.tx(n)[1:]+' == 0'))
        if n.type=='condition_clause' and re.fullmatch(r'\([\w.\->\[\]]+\)',s.tx(n)): L.append((n,s.tx(n)[:-1]+' != 0)'))
    p=pick(L)
    return p and [(p[0].start_byte,p[0].end_byte,p[1])]
@mu(3)
def loopform(s):
    n=pick([n for n in s.nodes if n.type in('for_statement','while_statement')])
    if not n: return
    b=n.child_by_field_name('body'); bt=s.tx(b); bi=bt[1:-1] if bt.startswith('{') else bt
    if n.type=='while_statement':
        c=s.tx(n.child_by_field_name('condition'))[1:-1]; k=random.randrange(3)
        return [(n.start_byte,n.end_byte,['for (; %s;) { %s }'%(c,bi),'if (%s) { do { %s } while (%s); }'%(c,bi,c),'for (;;) { if (%s) break; %s }'%(neg(c),bi)][k])]
    g=lambda k:(lambda x:s.tx(x) if x is not None else '')(n.child_by_field_name(k)); i,c,u=g('initializer'),g('condition'),g('update')
    if 'continue' in bi or not c: return
    i=i.rstrip(';'); k=random.randrange(4)
    if k==0: r='{ %s; while (%s) { %s %s; } }'%(i,c,bi,u)
    elif k==1: r='{ %s; if (%s) { do { %s %s; } while (%s); } }'%(i,c,bi,u,c)
    elif k==2: r='{ %s; for (; %s; %s) { %s } }'%(i,c,u,bi)
    else:
        c2=c.replace(' < ',' != ') if ' < ' in c else c.replace(' != ',' < ')
        if c2==c: return
        o=n.child_by_field_name('condition'); return [(o.start_byte,o.end_byte,c2)]
    return [(n.start_byte,n.end_byte,r)]
@mu(2)
def incform(s):
    n=pick([n for n in s.nodes if n.type=='update_expression'])
    if not n: return
    t=s.tx(n); m=re.fullmatch(r'(\+\+|--)(.+)',t) or re.fullmatch(r'(.+?)(\+\+|--)',t)
    if not m: return
    op,x=(m[1],m[2]) if m[1] in('++','--') else (m[2],m[1])
    return [(n.start_byte,n.end_byte,random.choice([op+x,'%s %s= 1'%(x,op[0]),'%s = %s %s 1'%(x,x,op[0])]))]
@mu(3)
def compound(s):
    L=[]
    for n in s.nodes:
        if n.type=='assignment_expression':
            l=s.tx(n.child_by_field_name('left')); r=n.child_by_field_name('right'); op=s.tx(n.child_by_field_name('operator')); rt=s.tx(r)
            if op!='=' : L.append((n,'%s = %s %s (%s)'%(l,l,op[:-1],rt)))
            elif r.type=='binary_expression' and s.tx(r.child_by_field_name('left'))==l: L.append((n,'%s %s= %s'%(l,s.tx(r.child_by_field_name('operator')),s.tx(r.child_by_field_name('right')))))
    p=pick(L)
    return p and [(p[0].start_byte,p[0].end_byte,p[1])]
@mu(3)
def ptrform(s):
    L=[]
    for n in s.nodes:
        t=s.tx(n)
        if n.type=='subscript_expression':
            a=n.child_by_field_name('argument'); i=[x for x in n.children if x.type=='subscript_argument_list']
            if i: it=s.tx(i[0])[1:-1]; L.append((n,'(*(%s + %s))'%(s.tx(a),'('+it+')' if ' ' in it else it)))
        if n.type=='pointer_expression' and t.startswith('&'):
            q=n.children[-1]
            if q.type=='subscript_expression':
                a=q.child_by_field_name('argument'); i=[x for x in q.children if x.type=='subscript_argument_list']
                if i: L.append((n,'(%s + %s)'%(s.tx(a),s.tx(i[0])[1:-1])))
    p=pick(L)
    return p and [(p[0].start_byte,p[0].end_byte,p[1])]
# off (verifier, 2026-12-22)
def restrict(s):
    L=[]
    for f in s.fns:
        for n in walk(f.child_by_field_name('declarator')):
            if n.type=='parameter_declaration':
                d=n.child_by_field_name('declarator')
                if d is not None and d.type in('pointer_declarator','reference_declarator'):
                    i=d.children[-1]
                    if '__restrict' in s.tx(n): L.append([(n.start_byte,n.end_byte,s.tx(n).replace('__restrict ',''))])
                    elif i.type=='identifier': L.append([(i.start_byte,i.start_byte,'__restrict ')])
    return pick(L)
@mu(2)
def std17(s):
    if '// iblis: std:c++17' in s.text: return [(m.start(),m.end(),'') for m in [re.search(r'// iblis: std:c\+\+17[ \t]*\n',s.text)]]
    return [(0,0,'// iblis: std:c++17\n')]
@mu(2)
def inlinekw(s):
    L=[]
    for f in s.fns:
        h=s.b[f.start_byte:f.child_by_field_name('body').start_byte].decode()
        if '__forceinline' in h: i=f.start_byte+h.index('__forceinline'); L.append([(i,i+13,'inline')])
        elif re.match(r'\s*inline ',h): i=f.start_byte+h.index('inline'); L.append([(i,i+6,'__forceinline')])
    return pick(L)
@mu(4)
def initlist(s):
    # constructor initialiser list entry -> body, or body assignment order
    L=[]
    for f in s.fns:
        il=[c for c in f.children if c.type=='field_initializer_list']; b=f.child_by_field_name('body')
        if il:
            it=[c for c in il[0].children if c.type=='field_initializer']
            if not it: continue
            k=random.random()
            if k<0.5 and len(it)>1:
                i=random.randrange(len(it)-1); a,c=it[i],it[i+1]; L.append([(a.start_byte,a.end_byte,s.tx(c)),(c.start_byte,c.end_byte,s.tx(a))])
            else:
                x=it[-1]; m=re.fullmatch(r'(\w+)\((.*)\)',s.tx(x),re.S)
                if not m: continue
                st=il[0].start_byte if len(it)==1 else it[-2].end_byte
                L.append([(st,x.end_byte,''),(b.start_byte+1,b.start_byte+1,'\n%s = %s;'%(m[1],m[2] or '0'))])
    return pick(L)
@mu(3)
def scope(s):
    c=pick(stmts(s))
    if not c: return
    i=random.randrange(len(c)); j=random.randrange(i,len(c))
    return [(c[i].start_byte,c[i].start_byte,'{ '),(c[j].end_byte,c[j].end_byte,' }')]
@mu(3)
def castexpr(s):
    n=pick([n for n in s.nodes if n.type in('field_expression','subscript_expression','identifier') and n.parent.type=='binary_expression'])
    if not n: return
    return [(n.start_byte,n.end_byte,'(%s)%s'%(random.choice(['int','unsigned int','long long','unsigned long long']),s.tx(n)))]
@mu(2)
def uncast(s):
    n=pick([n for n in s.nodes if n.type=='cast_expression'])
    return n and [(n.start_byte,n.end_byte,s.tx(n.child_by_field_name('value')))]
@mu(3)
def andsplit(s):
    L=[]
    for n in ifs(s):
        c,a,e=parts(n); ct=s.tx(c)[1:-1]
        if e is None and ' && ' in ct and '||' not in ct: x,y=ct.split(' && ',1); L.append((n,'if (%s) { if (%s) %s }'%(x,y,s.tx(a))))
        if e is None and ' || ' in ct and '&&' not in ct: x,y=ct.split(' || ',1); L.append((n,'if (%s) %s if (%s) %s'%(x,s.tx(a),y,s.tx(a))))
        if e is None and a.type=='compound_statement':
            k=[x for x in a.children if x.type in STM]
            if len(k)==1 and k[0].type=='if_statement' and parts(k[0])[2] is None:
                c2,a2,_=parts(k[0]); L.append((n,'if (%s && %s) %s'%(ct,s.tx(c2)[1:-1],s.tx(a2))))
    p=pick(L)
    return p and [(p[0].start_byte,p[0].end_byte,p[1])]
@mu(2)
def paramref(s):
    L=[]
    for f in s.fns:
        h=s.b[f.start_byte:f.child_by_field_name('body').start_byte].decode()
        if not re.search(r'\binline\b|__forceinline',h) : continue
        for n in walk(f.child_by_field_name('declarator')):
            if n.type=='parameter_declaration':
                t=s.tx(n); m=re.fullmatch(r'const (.+?)& (\w+)',t)
                if m: L.append((n,'%s %s'%(m[1],m[2]))); continue
                m=re.fullmatch(r'((?:unsigned |const )?[\w ]+\*?) (\w+)',t)
                if m: L.append((n,('const %s& %s' if '*' not in m[1] else '%s const& %s')%(m[1],m[2])))
    p=pick(L)
    return p and [(p[0].start_byte,p[0].end_byte,p[1])]
# zeroing with memset (lane 18, 2026-12-22): the image zeroes a 4 or 8 byte field through eax/rax
@mu(3)
def zeromem(s):
    L=[]
    for n in stmts_all(s):
        m=re.fullmatch(r'([\w.\->\[\]]+) = (?:0|nullptr|0x0|NULL|0U|0ULL|0LL);',s.tx(n))
        if m and ('->' in m[1] or '.' in m[1]): L.append((n,m[1]))
    p=pick(L)
    if not p: return
    e=[(p[0].start_byte,p[0].end_byte,'memset(&%s, 0, sizeof(%s));'%(p[1],p[1]))]
    if 'memset' not in s.b.decode(): e.append((0,0,'#include <string.h>\n'))
    return e
def stmts_all(s): return [n for n in s.nodes if n.type=='expression_statement']
# non-original levers, used only when hacks are on
def volread(s):
    n=pick([n for n in s.nodes if n.type=='field_expression' and n.parent.type not in('call_expression',) and not (n.parent.type=='assignment_expression' and n.parent.child_by_field_name('left')==n) and not (n.parent.type=='pointer_expression')])
    return n and [(n.start_byte,n.end_byte,'*(decltype(%s) volatile*)&%s'%(s.tx(n),s.tx(n)))]
HACK={'volread':(4,volread)}
def mutate(text,hacks=False,k=1):
    """returns (text, [names]) or None"""
    names=[]
    M=dict(MU); 
    if hacks: M.update(HACK)
    ks=list(M); ws=[M[x][0] for x in ks]
    for _ in range(k):
        for _t in range(20):
            nm=random.choices(ks,ws)[0]; s=Src(text)
            try: e=M[nm][1](s)
            except Exception: e=None
            if e:
                e=[x for x in e if x]; ee=sorted(e)
                if any(a[1]>b[0] for a,b in zip(ee,ee[1:])): continue
                t=apply(s,e)
                if t!=text: text=t; names.append(nm); break
        else: return None
    return text,names

def dup_writes(text):
    """assignments that appear twice with the same text in one block, with no branch or label between: a store repeated for nothing"""
    s=Src(text); k=0
    for f in s.fns:
        for n in walk(f):
            if n.type!='compound_statement': continue
            seen={}
            for c in n.children:
                if c.type!='expression_statement': 
                    if c.type in('if_statement','for_statement','while_statement','do_statement','switch_statement'): seen={}
                    continue
                t=re.sub(r'\s+','',s.tx(c)); m=re.fullmatch(r'([^=(]+)=([^=].*);',t)
                if m:
                    if m[1] in seen and not re.search(r'\b%s\b'%re.escape(m[1].split('.')[-1].split('>')[-1]),m[2]): k+=1
                    seen[m[1]]=1
    return k
def writes(text):
    """how often each member or local is assigned a constant, by last name: {name: count}"""
    s=Src(text); c={}
    for f in s.fns:
        for n in walk(f):
            if n.type=='assignment_expression' and s.tx(n.child_by_field_name('operator'))=='=':
                k=re.split(r'\.|->',re.sub(r'\s+','',s.tx(n.child_by_field_name('left'))))[-1]; c[k]=c.get(k,0)+1
    return c
def unused(text):
    """declarations of locals nothing reads: [(start,end)] when their initialiser has no call"""
    s=Src(text); out=[]
    for n,nm,val,_ in decls(s):
        name=s.tx(nm); u=[x for x in walk(n.parent) if x.type=='identifier' and s.tx(x)==name and x.start_byte!=nm.start_byte]
        if not u: out.append((n.start_byte,n.end_byte,any(x.type=='call_expression' for x in walk(val))))
    return out

# --- added Dec 23: forms that solved quest functions
def inner(t):
    t=t.strip(); return t[1:-1] if t.startswith('{') else t
def rets(t): return bool(re.search(r'(?:return[^;]*;|break;|continue;)\s*$',inner(t).strip()))
@mu(6)
def duptail(s):
    C=[]
    for c in stmts(s):
        for i,x in enumerate(c[:-1]):
            if x.type=='if_statement' and not any(y.type=='declaration' for y in c[i+1:]) and sum(len(s.tx(y)) for y in c[i+1:])<500: C.append((c,i))
    if not C: return
    c,i=pick(C); n=c[i]; co,a,e=parts(n); r='\n'.join(s.tx(y) for y in c[i+1:])
    A=inner(s.tx(a)); E=inner(s.tx(e)) if e is not None else ''
    if random.random()<0.5 and not s.tx(c[-1]).startswith('return'):
        return [(n.start_byte,c[-1].end_byte,'if %s { %s%s return; }\n%s\n%s'%(s.tx(co),A,'' if rets(A) else r,E,r))] if c[-1].parent.parent.type=='function_definition' and s.tx(c[-1].parent.parent).lstrip().startswith(('void','static void','inline void')) else None
    return [(n.start_byte,c[-1].end_byte,'if %s { %s%s } else { %s%s }'%(s.tx(co),A,'' if rets(A) else '\n'+r,E,'' if rets(E) else '\n'+r))]
@mu(3)
def untail(s):
    C=[]
    for n in ifs(s):
        c,a,e=parts(n)
        if e is None or a.type!='compound_statement' or e.type!='compound_statement': continue
        x=[y for y in a.children if y.type in STM]; z=[y for y in e.children if y.type in STM]
        if x and z and s.tx(x[-1])==s.tx(z[-1]): C.append((n,x[-1],z[-1]))
    if not C: return
    n,x,z=pick(C); return [(x.start_byte,x.end_byte,''),(z.start_byte,z.end_byte,''),(n.end_byte,n.end_byte,'\n'+s.tx(x))]
@mu(4)
def chain_switch(s):
    C=[]
    for n in ifs(s):
        x=None; cs=[]; m=n; d=None
        while m is not None:
            if m.type!='if_statement': d=m; break
            c,a,e=parts(m); k=re.fullmatch(r'\(\s*(.+?)\s*==\s*(-?\w+|\'[^\']*\')\s*\)',s.tx(c),re.S)
            if not k or (x is not None and k[1]!=x): cs=None; break
            x=k[1]; cs.append((k[2],a)); m=e
        if cs and '&&' not in x and '||' not in x and 'break' not in s.tx(n): C.append((n,x,cs,d))
    if not C: return
    n,x,cs,d=pick(C)
    return [(n.start_byte,n.end_byte,'switch (%s) { %s%s }'%(x,' '.join('case %s: { %s%s }'%(k,inner(s.tx(a)),'' if rets(s.tx(a)) else ' break;') for k,a in cs),' default: { %s break; }'%inner(s.tx(d)) if d is not None else ''))]
@mu(4)
def localcmp(s):
    C=[]
    for n in ifs(s):
        t=s.tx(n.child_by_field_name('condition'))
        for f in set(re.findall(r'\b\w+(?:->\w+)+',t)):
            if n.parent.type=='compound_statement' and t.find(f)<12: C.append((n,f))
    if not C: return
    n,f=pick(C); c=n.child_by_field_name('condition'); v='local_%d'%(n.start_byte%997)
    return [(n.start_byte,n.start_byte,'const auto %s = %s;\n'%(v,f)),(c.start_byte,c.end_byte,s.tx(c).replace(f,v))]
RT=re.compile(r'((?:__forceinline|inline)[^\n;{}()]*?\b(?:unsigned int|unsigned|int|auto)\s+(\w+)\s*\([^{}]*\)\s*)\{\s*(?:return\s+(!?)(\w+)(?:\s*[!=]=\s*nullptr)?\s*\?\s*([^:;]+?)\s*:\s*([^:;]+);|if\s*\((!?)(\w+)\)\s*return\s+([^;]+);\s*return\s+([^;]+);)\s*\}')
@mu(5)
def ret_init(s):
    C=[m for m in RT.finditer(s.text)]
    if not C or not s.text.isascii(): return
    m=pick(C); ng,p,x,y=(m[3],m[4],m[5],m[6]) if m[4] else (m[7],m[8],m[9],m[10])
    if ng: x,y=y,x
    t=random.choice(('int','unsigned int')); hd=re.sub(r'\b(?:unsigned int|unsigned|int)\s+(?=%s\b)'%m[2],t+' ',m[1])
    return [(m.start(),m.end(),'%s{ %s n = %s; if (%s) n = %s; return n; }'%(hd,t,y,p,x))]
