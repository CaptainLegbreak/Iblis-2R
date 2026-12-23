"""python3 gen_link.py VA... : source for a function that links several built-in script functions, read from the image"""
import sys,re; sys.path.insert(0,'/root/s/eq'); import bind,auto,ovl
P=open('/home/claude/iblis-2r/queue/matched/141083170/candidate.cpp').read()
a=P.index('struct D2Args14061D930Strc;'); b=P.index('__forceinline bool Link('); c=P.index('// Gives the compiler of the scripts the code of two')
CONST={'extra':{}}
def protos(addrs):
    """prototype lines, and for each address its parameter types"""
    out=''; sig={}
    for x in addrs:
        p=bind.proto(x)
        for l in p.split('\n'):
            if l.strip() and l not in out.split('\n'): out+=l+'\n'
        m=re.search(r'\bsub_0+%s\((.*)\);'%x,p); s=re.sub(r'\(\*\s*\w+\)','(*)',m[1])
        # drop parameter names
        parts=[];d=0;cur=''
        for ch in s:
            if ch=='(': d+=1
            if ch==')': d-=1
            if ch==',' and d==0: parts.append(cur); cur=''
            else: cur+=ch
        if cur.strip(): parts.append(cur)
        q=[]
        for z in parts:
            z=z.strip()
            if '(*)' not in z:
                z2=re.sub(r'\s*\b\w+$','',z) if re.match(r'.*[\w*&\s]\b\w+$',z) and not re.fullmatch(r'(const )?(unsigned )?\w+( \w+)?[*& ]*',z) else z
                if re.fullmatch(r'(const )?(unsigned )?\w+\s*[*&]*\s+\w+',z) and z not in('unsigned int','unsigned long','const void'): z2=re.sub(r'\s+\w+$','',z) 
                z=re.sub(r'([*&])\s*\w+$',r'\1',z2)
            q.append(z)
        sig[x]=(re.search(r'(\w[\w\s*]*?)\s*\bsub_0+%s\('%x,p.split('\n')[[i for i,l in enumerate(p.split(chr(10))) if re.search(r'\bsub_0+%s\('%x,l)][0]])[1].strip(),', '.join(q))
    return out,sig
def make(va,mode='true'):
    L=auto.links(int(va,16)); inst={}; order=[]
    for l in L:
        for k in('unpack','fn'):
            ad='%X'%int(l[k][0],16); inst.setdefault(ad,[]); 
            if ad not in order: order.append(ad)
            if l[k][1] not in inst[ad]: inst[ad].append(l[k][1])
    pr,sig=protos(order)
    lines=pr.split('\n')
    for ad,I in inst.items():
        if len(I)>1:
            k=[i for i,l in enumerate(lines) if re.search(r'\bsub_0+%s\('%ad,l)][0]
            TY=[t for t in ovl.TY if t!=sig[ad][1]]
            add=[]
            for n in range(len(I)-1): add+=['%s sub_0000000%s(%s);   // 0x0000000%s'%(sig[ad][0],ad,TY[n],ad),ovl.W.strip()]
            lines[k+1:k+1]=add
    pr='\n'.join(lines)
    def ref(k,l):
        x=ref0(k,l); ad='%X'%int(l[k][0],16); m=re.search(r'\bsub_0+%s(?=\()'%ad,pr); return x.replace('sub_0000000'+ad,m[0])
    def ref0(k,l):
        ad='%X'%int(l[k][0],16); I=inst[ad]
        if len(I)==1: return '(void*)&sub_0000000'+ad
        TY=[t for t in ovl.TY if t!=sig[ad][1]]; n=I.index(l[k][1])
        return '(void*)(%s (*)(%s))&sub_0000000%s'%(sig[ad][0],sig[ad][1] if n==0 else TY[n-1],ad)
    sc={}
    for l in L: sc[l['scope']]=1
    V=lambda t,n:'TextView_141083170{ nullptr, 0 }' if t is None else 'TextView_141083170{ "%s", %d }'%(t,n[1] if n else len(t))
    body='// Gives the compiler of the scripts the code of %d built-in functions. False when any could not be added.\n// 0x0000000%s\nbool sub_0000000%s()\n{\n    Definition_141083170 tDefinition;\n'%(len(L),va,va)
    one=None
    if len(sc)==1 and L[0]['scope'] is not None: one='tScope'; body+='    const TextView_141083170 tScope = %s;\n'%V(L[0]['scope'],L[0]['slen'])[len('TextView_141083170'):]
    if mode=='true': body+='    bool bLinked = true;\n'
    H=P[:a]; sf=False
    for n,l in enumerate(L):
        if l['newu'] and l['newf']: body+='    tDefinition.tBinding.Set(%s, %s);\n'%(ref('unpack',l),ref('fn',l))
        elif l['newf']: sf=True; body+='    tDefinition.tBinding.SetFunction(%s);\n'%ref('fn',l)
        elif l['newu']: body+='    tDefinition.tBinding.pUnpack = %s;\n'%ref('unpack',l)+('    tDefinition.tBinding.nIndex = g_0000000141D38140;\n' if l['newi'] else '')
        elif l['newi']: body+='    tDefinition.tBinding.nIndex = g_0000000141D38140;\n'
        if l['idx']==('i',0): body+='    tDefinition.tBinding.nIndex = 0;\n'
        ca='Link(%s, %s, tDefinition.tBinding)'%(one or V(l['scope'],l['slen']),V(l['name'],l['len']))
        if n==0 and mode=='first': body+='    const bool bFirst = %s;\n    bool bLinked = bFirst;\n'%ca
        elif n==0 and mode=='second': body+='    const bool bFirst = %s;\n'%ca
        elif n==1 and mode=='second': body+='    bool bLinked = %s;\n    bLinked &= bFirst;\n'%ca
        elif n==0 and mode=='base': body+='    bool bLinked = %s;\n'%ca
        else: body+='    bLinked &= %s;\n'%ca
    if sf: H=H.replace('    __forceinline void Set(void* pNewUnpack','    __forceinline void SetFunction(void* pNewFunction)\n    {\n        pFunction = pNewFunction;\n        nIndex = g_0000000141D38140;\n    }\n    __forceinline void Set(void* pNewUnpack',1)
    return H+pr+'\n'+P[b:c]+body+'    return bLinked;\n}\n'
VA=None
def gen():
    for m in('true','first','base','second'): yield m,make(VA,m)
if __name__=='__main__':
    for va in sys.argv[1:]:
        for m in('true','first','base','second'): open('/root/s/eq/l_%s_%s.cpp'%(va,m),'w').write(make(va,m))
