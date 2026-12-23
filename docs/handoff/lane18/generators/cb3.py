import sys
sys.argv=['x']
src=open('/home/claude/gen/cb.py').read().split("make('1410F8460'")[0]
exec(src)
def gens(v):
    """every registration block in v"""
    _,_,_,_,L=svc.gen(v,{}); cut=[k for k,x in enumerate(L) if x=='call 140069E00']; R=[]
    starts=[next(j for j in range(c,-1,-1) if L[j].startswith('movzx eax, b[')) for c in cut]
    ends=cut[1:]+[len(L)]
    for a,c,e in zip(starts,cut,ends):
        P=L[a-25 if a>25 else 0:c]
        name=re.search(r'\[([0-9A-F]+)\]',L[a])[1]; n=int(next(re.search(r'r8d, (0x[0-9a-f]+)',x)[1] for x in L[a:c] if x.startswith('and r8d')),0)
        h=int([re.search(r', (0x[0-9a-f]+)$',x)[1] for x in L[a-3:c] if re.match(r'mov d\[r\w\w \- \w+\], 0x[0-9a-f]{5,}$',x) and '0x3f800000' not in x][-1],0)
        M_=[]
        for k in [k for k in range(c,e) if L[k]=='call 14005CDA0']:
            ln=s=idn=opt=key=None
            for x in L[k-4:k]:
                m=re.match(r'mov r8d, (\w+)',x); ln=int(m[1],0) if m else ln
                m=re.match(r'lea rdx, \[([0-9A-F]{9})\]',x); s=m[1] if m else s
            for x in L[k:k+9]:
                m=re.match(r'movabs r\w+, (0x\w+)',x); idn=int(m[1],0) if m else idn
                m=re.match(r'mov d\[(.*?)\], (\w+)',x)
                if m:
                    if opt is None: opt='0' if m[2][0]=='r' or m[2][0]=='e' else m[2]
                    else: key=m[2]
            M_.append((ln,s,idn,opt,key))
        slot=next(x for x in L[c:e] if re.match(r'call q\[rax( \+ 8)?\]$',x))
        N=st(name); assert len(N)==n,(N,n)
        R.append((name,N,h,M_,'AddService' if '+ 8' in slot else 'AddListener'))
    return R
def regfn(v,k,r):
    name,N,h,M_,meth=r
    b=f'''// {N}: registers its methods on the channel with this id (inlined in the function below).
__forceinline void Register{k}_{v}(unsigned int nChannel)
{{
    Service_{v} tService;
    tService.nHash = 0x{h:08X};
    Param2_140069E00 tLength = {{ g_0000000{name}[0] ? sizeof(g_0000000{name}) - 1 : 0 }};
    sub_0000000140069E00((String_140035890*)&tService.tName, g_0000000{name}, tLength);
    tService.tMethods.Reserve({len(M_)});
'''
    for ln,s,idn,op,key in M_:
        S=st(s); assert len(S)==ln,(S,ln)
        b+=f'    tService.tMethods.Set({int(key,0)}, Value_141271720("{S}", {ln}, 0x{idn:016X}ull, {int(op,0)}));\n'
    return b+f'    g_0000000141EBC5B8.pSink->{meth}(nChannel, 0x{h:08X}, tService);\n}}\n\n'
if __name__=='__main__':
    for v in '14111F2E0 1410F0E70 14113C150'.split():
        for r in gens(v): print(v,r)
