import re,sys
sys.path.insert(0,'/root/s/perm')
import mut
BASIC={'void','int','char','short','long','bool','float','double','unsigned','signed','const','volatile','__int64','__stdcall','__cdecl','wchar_t','size_t'}
def splitargs(t):
    out=[];d=0;c=''
    for ch in t:
        if ch in '(<[': d+=1
        if ch in ')>]': d-=1
        if ch==',' and d==0: out.append(c.strip()); c=''
        else: c+=ch
    if c.strip(): out.append(c.strip())
    return out
def strip_name(p):
    p=re.sub(r'=.*','',p).strip()
    m=re.match(r'^(.*?[\s*&])([A-Za-z_]\w*)$',p)
    if m and m[2] not in BASIC and m[1].strip() not in('const','struct','unsigned','signed'): return m[1].strip()
    return p
def fix(s,name,va,tree):
    """replace our declaration of free function `name` by the tree's text, casting at the calls"""
    base=name.split('::')[-1]
    m=re.search(r'(?m)^([^\n/]*?)\b%s\s*\(([^;]*)\)([^;]*);([ \t]*// %s[^\n]*)'%(re.escape(base),va),s,re.I)
    if not m: return None
    ours_ret=m[1].strip(); ours_args=[strip_name(x) for x in splitargs(m[2])]
    t=re.match(r'^(.*?)\b%s\s*\((.*)\)([^)]*);?$'%re.escape(base),tree.strip(),re.S)
    if not t: return None
    tr=t[1].strip(); ta=[strip_name(x) for x in splitargs(t[2])]
    if ta==['void']: ta=[]
    if len(ta)!=len(ours_args) or '...' in t[2]: return None
    ids=[x for x in re.findall(r'[A-Za-z_]\w*',tr+' '+' '.join(ta)) if x not in BASIC]
    fwd=''.join('struct %s;\n'%x for x in dict.fromkeys(ids) if not re.search(r'\b(struct|class|union|enum)\s+%s\b'%x,s) and not re.search(r'\btypedef\b[^;]*\b%s;'%x,s))
    decl=fwd+(tree.strip().rstrip(';')+';')+m[4]
    s=s[:m.start()]+decl+s[m.end():]
    S=mut.Src(s); ed=[]
    norm=lambda x: re.sub(r'\s+','',x)
    for f in S.fns:
        for n in mut.walk(f):
            if n.type=='call_expression' and S.tx(n.child_by_field_name('function'))==base:
                a=[x for x in n.child_by_field_name('arguments').children if x.is_named]
                if len(a)!=len(ta): return None
                for x,o,u in zip(a,ours_args,ta):
                    if norm(o)!=norm(u) and u.strip() not in('void*','const void*'):
                        ed.append((x.start_byte,x.start_byte,('(%s)'%u) + ('(' if x.type in('binary_expression','conditional_expression') else ''))); 
                        if x.type in('binary_expression','conditional_expression'): ed.append((x.end_byte,x.end_byte,')'))
                if norm(ours_ret.replace('extern','').replace('struct ',''))!=norm(tr) and tr!='void' and n.parent.type!='expression_statement' and ours_ret!='void':
                    ed.append((n.start_byte,n.start_byte,'(%s)'%ours_ret.replace('extern ','').replace('"C" ','')))
    b=S.b
    for a,e,r in sorted(ed,key=lambda x:-x[0]): b=b[:a]+r.encode()+b[e:]
    return b.decode()
