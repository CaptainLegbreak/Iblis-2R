"""offs.py: where Release puts a member at another offset than Debug, move the member (the pad before it) in the draft."""
import re,difflib,collections,itertools
HEX=re.compile(r'(?<=[+\- ])0x[0-9a-f]+(?=\])')
def deltas(a,o):
    """[(ours, original)] displacement changes between aligned replaced instructions; also ones that stayed"""
    ch=collections.Counter(); same=collections.Counter()
    ta=[HEX.sub('#',x[0]) if 'rsp' not in x[0] else x[0] for x in a]; to=[HEX.sub('#',x[0]) if 'rsp' not in x[0] else x[0] for x in o]
    sm=difflib.SequenceMatcher(None,ta,to,autojunk=False)
    for t,i1,i2,j1,j2 in sm.get_opcodes():
        if t!='equal': continue
        for x,y in zip(a[i1:i2],o[j1:j2]):
            if 'rsp' in x[0]: continue
            p,q=HEX.findall(x[0]),HEX.findall(y[0])
            for u,v in zip(p,q): (same if u==v else ch)[(int(u,16),int(v,16))]+=1
    return ch,same
MEM=re.compile(r'^(?P<ind>[ \t]*)(?P<d>[^\n;/]+;)[ \t]*//[ \t]*\+?0x(?P<o>[0-9A-Fa-f]+)\b[^\n]*$',re.M)
PAD=re.compile(r'(char\s+\w+\[)(0x[0-9A-Fa-f]+|\d+)(\];)')
def shift(src,ch,same):
    keep={u for u,_ in same}
    want={u:v for (u,v),_ in ch.most_common()}
    lines=src.split('\n'); cur=0; n=0; instruct=False
    for i,l in enumerate(lines):
        if re.match(r'\s*};?',l) and '{' not in l: cur=0
        m=re.match(r'^[^/;]+;\s*//\s*\+?0x([0-9A-Fa-f]+)\b',l)
        if not m or '(' in l.split('//')[0]: continue
        off=int(m[1],16); need=None
        if off in want and off not in keep: need=want[off]-off
        elif off in keep and cur: need=0
        if need is None or need==cur: continue
        # the pad in front
        for j in range(i-1,max(-1,i-3),-1):
            p=PAD.search(lines[j])
            if p:
                v=int(p[2],0)+need-cur
                if v>=0:
                    lines[j]=lines[j][:p.start()]+p[1]+'0x%X'%v+p[3]+lines[j][p.end():] if v else ''
                    cur=need; n+=1
                break
            if ';' in lines[j]: break
    return '\n'.join(lines),n

IMM=re.compile(r'(?<![\w])(?:0x[0-9a-f]+|\d+)(?![\w\]])')
def imms(a,o):
    ch=collections.Counter(); same=set()
    f=lambda x: IMM.sub('#',x) if not x.startswith(('J','ret')) else x
    ta=[f(x[0]) for x in a]; to=[f(x[0]) for x in o]
    for t,i1,i2,j1,j2 in difflib.SequenceMatcher(None,ta,to,autojunk=False).get_opcodes():
        if t!='equal': continue
        for x,y in zip(a[i1:i2],o[j1:j2]):
            if 'rsp' in x[0]: continue
            for u,v in zip(IMM.findall(x[0]),IMM.findall(y[0])):
                if u!=v: ch[(int(u,0),int(v,0))]+=1
                else: same.add(int(u,0))
    return ch,same
def lits(src,ch,same):
    n=0; M={}
    for (u,v),_ in ch.items():
        if u in same or u<8: continue
        M.setdefault(u,v)
    def r(m):
        nonlocal n
        try: k=int(m[0].rstrip('uUlL'),0)
        except ValueError: return m[0]
        if k in M: n+=1; return ('0x%X'%M[k]) if m[0][:2].lower()=='0x' else str(M[k])
        return m[0]
    out=[]
    for l in src.split('\n'):
        c,s,k=l.partition('//')
        out.append(re.sub(r'(?<![\w.])(?:0[xX][0-9A-Fa-f]+|\d+)[uUlL]*(?![\w.])',r,c)+s+k if not l.lstrip().startswith('#') else l)
    return '\n'.join(out),n
def unused(src,rva):
    """the marked function's parameters that its body never names -> [(index,text)], header span"""
    m=re.search(r'^// 0x0*'+rva+r'[ \t]*\n',src,re.M|re.I)
    if not m: return None
    import gen
    b=src.find('{',m.end()); h=src[m.end():b]
    i=h.find('('); j=gen.closing(h,i)
    ps=gen.splitargs(h[i+1:j-1]); e=gen.closing(src,b); body=src[b:e]+h[j:]
    un=[]
    for k,p in enumerate(ps):
        T,n=gen.param(p)
        if not n or not re.search(r'(?<!\w)'+re.escape(n)+r'(?!\w)',body): un.append(k)
    return un,ps,(m.end()+i+1,m.end()+j-1)
