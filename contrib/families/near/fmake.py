# fmake.py VA... : write the factory in several forms, compare each, keep the best as work/<VA>/fbest.cpp
import sys,re,os,subprocess,itertools
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import fgen
os.chdir(os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)),'../../..'))); ENV={k:v for k,v in os.environ.items() if k!='TMPDIR'}
f32={0x3f800000:'1.0f',0x3f000000:'0.5f',0x40000000:'2.0f',0x3f400000:'0.75f',0x40a00000:'5.0f',0x41200000:'10.0f',0x40800000:'4.0f',0x3f733333:'0.95f',0x3e99999a:'0.3f',0x3f4ccccd:'0.8f'}
SPLIT=''
SP2=bool(os.environ.get('SP2'))
def members(st):
    """list of (off,size,kind,decl,[init lines])"""
    zr=list(dict.fromkeys(v[2] for o,w,v in st if w in(4,8) and v[0]=='c' and v[1]==0 and len(v)>2))
    # the zero registers that hold 0.0f: '' none, 'f2' all but the first, 'f1' the first, 'fa' all
    FL=set({'':[], 'f2':zr[1:], 'f1':zr[:1], 'fa':zr,'l':zr[-1:]}.get(SPLIT,[])); isf=lambda v:len(v)>2 and v[2] in FL
    MS=set({'m1':zr[:1],'m2':zr[1:]}.get(SPLIT,[])); ism=lambda v:len(v)>2 and v[0]=='c' and v[1]==0 and v[2] in MS
    M=[]; S=dict((o,(w,v)) for o,w,v in st if o); used=set()
    vt=[(o,v) for o,w,v in st if o==0][-1][1][1] if any(o==0 for o,_,_ in st) else None
    seq=[o for o,_,_ in st]
    for o,w,v in sorted(st):
        if o==0 or o in used: continue
        if v[0]=='s' and w==8 and v[1]==o+0x18 and S.get(o+8,(0,('c',1)))[1][:2]==('c',0) and S.get(o+16,(0,('',0)))[1][0]=='c' and S.get(o+16)[1][1]>>63==1 or (v[0]=='s' and w==8 and v[1]==o+0x18 and S.get(o+16,(0,('c',0)))[1][0]=='c' and S.get(o+16,(0,('c',0)))[1][1]>>59==1 and S.get(o+8,(0,('c',1)))[1][:2]==('c',0)):
            cap=S[o+16][1][1]; txt=(o+0x18) in S and (S[o+0x18][0],S[o+0x18][1][:2])==(1,('c',0)) and cap&0xff==0xf
            used|={o,o+8,o+16}|({o+0x18} if txt else set())
            M.append((o,0x28 if txt else 0x18,'str' if txt else 'arr',cap)); continue
        if ism(v) and w in(4,8): M.append((o,w,'mz',0)); continue
        if w==16: M.append((o,16,'zero',0)); continue
        if w==8 and v[0]=='c':
            lo,hi=v[1]&0xffffffff,v[1]>>32
            if v[1]==0 and isf(v): M+=[(o,4,'fz',0),(o+4,4,'fz',0)]
            elif v[1]==0 and SPLIT=='i2' and len(v)>2 and v[2]!=zr[0]: M+=[(o,4,'int',0),(o+4,4,'int',0)]
            elif v[1]==0 and o%8==0: M.append((o,8,'ptr',0))
            elif v[1]==0: M+= [(o,4,'int',0),(o+4,4,'int',0)]
            elif hi==0 and lo in f32: M+=[(o,4,'int',lo),(o+4,4,'fz' if FL or SPLIT=='h' else 'int',0)]
            elif o%8==0: M.append((o,8,'u64',v[1]))
            else: M+=[(o,4,'int',lo),(o+4,4,'int',hi)]
            continue
        if w==8: M.append((o,8,'self' if v[0]=='s' else 'glob',v[1])); continue
        if w==4 and v[0]=='c' and v[1]==0 and isf(v): M.append((o,4,'fz',0)); continue
        if w==4: M.append((o,4,'int',v[1])); continue
        if w==2: M+=[(o,1,'byte',v[1]&255),(o+1,1,'byte',v[1]>>8&255)]; continue
        if w==1: M.append((o,1,'byte',v[1])); continue
    # merge zero runs
    out=[]
    for m in M:
        if m[2]=='zero' and out and out[-1][2]=='zero' and out[-1][0]+out[-1][1]==m[0]: out[-1]=(out[-1][0],out[-1][1]+16,'zero',0)
        elif m[2]=='mz' and out and out[-1][2]=='mz' and out[-1][0]+out[-1][1]==m[0]: out[-1]=(out[-1][0],out[-1][1]+m[1],'mz',0)
        else: out.append(m)
    return vt,out,seq
def emit(v,r,form):
    order,vpos,style,tail=form; a=int(v,16); vt,M,seq=members(r['st']); G=[]; 
    pre=''; T='Object_'+v; cls=[]; ini={}
    pos=8; need_str=any(m[2]=='str' for m in M); arrs=sorted({m[3]&0xffffffff for m in M if m[2]=='arr'})
    for o,s,k,c in sorted(M):
        if o>pos: cls.append('    char unk0x%03X[0x%X - 0x%X];'%(pos,o,pos))
        n='%03X'%o; P='pThis->'
        if k=='str': cls.append('    String_%s t%s;'%(v,n)); df=seq.index(o)<seq.index(o+8) and any(m[2]=='str' and seq.index(m[0])>seq.index(m[0]+8) for m in M) or (seq.index(o)<seq.index(o+8) and SP2); ini[o]=[P+('t%s.InitDataFirst();' if df else 't%s.Init();')%n]
        elif k=='arr':
            cls.append('    Array_%s t%s;'%(v,n)); ini[o]=[P+'t%s.nSize = 0;'%n,P+'t%s.pData = %st%s.aInline;'%(n,P,n),P+'t%s.nCapacity = 0x%Xull;'%(n,c)]; s=0x18
        elif k=='zero': cls.append('    void* a%s[%d];'%(n,s//8)); ini[o]=['memset(%sa%s, 0, sizeof(%sa%s));'%(P,n,P,n)]
        elif k=='ptr': cls.append('    void* p%s;'%n); ini[o]=[P+'p%s = 0;'%n]
        elif k=='u64': cls.append('    unsigned long long n%s;'%n); ini[o]=[P+'n%s = 0x%Xull;'%(n,c)]
        elif k=='int':
            if c in f32: cls.append('    float f%s;'%n); ini[o]=[P+'f%s = %s;'%(n,f32[c])]
            else: cls.append('    int n%s;'%n); ini[o]=[P+'n%s = %s;'%(n,c if c<0x80000000 else c-(1<<32) if c!=0x80000000 else '(int)0x80000000')]
        elif k=='mz': cls.append('    %s a%s[%d];'%('int',n,s//4)); ini[o]=['memset(%sa%s, 0, sizeof(%sa%s));'%(P,n,P,n)]
        elif k=='fz': cls.append('    float f%s;'%n); ini[o]=[P+'f%s = 0.0f;'%n]
        elif k=='byte':
            if c<2: cls.append('    bool b%s;'%n); ini[o]=[P+'b%s = %s;'%(n,'true' if c else 'false')]
            else: cls.append('    unsigned char n%s;'%n); ini[o]=[P+'n%s = 0x%X;'%(n,c)]
        elif k=='self': cls.append('    void* p%s;'%n); ini[o]=[P+'p%s = (char*)pThis + 0x%X;'%(n,c)]
        elif k=='glob': cls.append('    const void* p%s;'%n); ini[o]=[P+'p%s = g_%016X;'%(n,c)]; G.append(c)
        pos=o+s
        if k=='arr': cls.append('    char unk0x%03X[0x8];   // the first inline words'%pos) if False else None
    # comments with offsets
    for i,l in enumerate(cls):
        m=re.search(r'(?:t|a|p|n|f|b)([0-9A-F]{3,4})(?:\[\d+\])?;$',l)
        if m: cls[i]=l.ljust(44)+'// 0x%s'%m[1]
    if r['size']>pos: cls.append('    char unk0x%03X[0x%X - 0x%X];'%(pos,r['size'],pos))
    offs=sorted(ini) if order=='asc' else sorted(ini,key=lambda o:min([seq.index(x) for x in seq if x<=o<x+8] or [999])*10000+o)
    body=[ini[o] for o in offs]
    V=['pThis->pVtbl = g_%016X;'%vt]
    if vpos=='first': body=[V]+body
    elif vpos=='last': body=body+[V]
    elif vpos=='orig':
        k=sum(1 for o in offs if min([seq.index(x) for x in seq if x==o] or [0])<seq.index(0)); body=body[:k]+[V]+body[k:]
    elif vpos=='pen': body=body[:-1]+[V]+body[-1:]
    lines=['    '+x for b in body for x in b]
    base=r['base']; e=fgen.R.get('0x%016X'%base); bt='void* sub_%016X(void* pMemory, void* pFirst, void* pSecond);   // 0x%016X'%(base,base)
    if e and re.sub(r'\w+(?=[,)])','',e['text'])!=re.sub(r'\w+(?=[,)])','',bt.split('   //')[0]): bt+='\n// iblis: differs the caller passes the constructor its two arguments, which its body may never read'
    vol='volatile ' if style.startswith('v') else ''
    h='struct Allocator_%s\n{\n    virtual void Slot0();\n    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);\n};\nextern char g_0000000141A87F18[];   // 0x0000000141A87F18\n'%v
    for g in [vt]+[x for x in dict.fromkeys(G) if x!=vt]: h+='extern const char g_%016X[];   // 0x%016X\n'%(g,g)
    if any(m[2] in('zero','mz') for m in M): h+='extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);\n#pragma intrinsic(memset)\n'
    h+=bt+'\n\n'
    if need_str: h+='''// A string with a 16-byte inline buffer; the top bit of its capacity says the storage is its own buffer.
struct String_%s
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[16];                       // 0x18

    void Init()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000Full;
        pData[0] = 0;
    }

    void InitDataFirst()
    {
        pData = aInline;
        nSize = 0;
        nCapacity = 0x800000000000000Full;
        pData[0] = 0;
    }
};

'''%v
    if arrs: h+='// An array that starts out in the storage that follows it; the top bit of its capacity says so.\nstruct Array_%s\n{\n    void* pData;                            // 0x00\n    unsigned long long nSize;               // 0x08\n    unsigned long long nCapacity;           // 0x10\n    char aInline[1];                        // 0x18\n};\n\n'%v
    if arrs: h=h.replace('    char aInline[1];                        // 0x18\n','').replace('that follows it','that follows it'); 
    st='#pragma pack(push, 4)\nstruct %s\n{\n    const void* %spVtbl;'%(T,vol)+'\n'+'\n'.join(cls)+'\n};\n#pragma pack(pop)\n\n'
    if arrs: lines=[re.sub(r'(pThis->t\w+)\.aInline',r'&\1 + 1',l) for l in lines]
    call='sub_%016X(pThis, pFirst, pSecond);'%base
    c='inline %s* Construct_%s(%s* pThis, void* pFirst, void* pSecond)\n{\n    %s\n%s\n    return pThis;\n}\n\n'%(T,v,T,call,'\n'.join(lines))
    d='// Allocates the 0x%X-byte object from the shared allocator, runs the base constructor with the two arguments, then sets\n// the derived class\'s vtable and members. Null when the allocation fails.\n// 0x%016X\n%s* sub_%016X(void* pUnused, void* pFirst, void* pSecond)\n{\n'%(r['size'],a,T,a)
    A='reinterpret_cast<Allocator_%s*>(g_0000000141A87F18)->Alloc(0x%X, %d)'%(v,r['size'],r['align'])
    if tail=='tern': d+='    void* pMemory = %s;\n    return pMemory ? Construct_%s((%s*)pMemory, pFirst, pSecond) : 0;\n}\n'%(A,v,T); return h+st+c+d
    if tail=='if': d+='    %s* pThis = (%s*)%s;\n    if (pThis)\n    {\n        %s\n%s\n        return pThis;\n    }\n    return 0;\n}\n'%(T,T,A,call,'\n'.join('    '+l for l in lines)); return h+st+d
    if tail=='new':
        st2=st.replace('\n};\n#pragma pack(pop)','\n\n    %s(void* pFirst, void* pSecond)\n    {\n        sub_%016X(this, pFirst, pSecond);\n%s\n    }\n};\n#pragma pack(pop)'%(T,base,'\n'.join('    '+l.replace('pThis->','').replace('pThis','this') for l in lines)))
        d+='    return new (%s) %s(pFirst, pSecond);\n}\n'%(A,T); return h+'inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }\n\n'+st2+d
def score(v,name):
    o=subprocess.run(['python3','tools/match.py','0x'+v,'--scratch','--src','work/%s/%s.cpp'%(v,name)],capture_output=True,text=True,env=ENV).stdout
    L=[l for l in o.split('\n') if l and not l.startswith('(')]
    if not L: return 99999,o[:200]
    if L[0].startswith('EQUAL'): return 0,'EQUAL'
    if L[0].startswith('INCONS'): return 1,' '.join(L[1:4])[:400]
    m=re.search(r'(\d+) byte\(s\) differ',o)
    if m: return 10+int(m[1]),L[1][:150] if len(L)>1 else ''
    m=re.search(r'ours is (\d+) bytes, the original is (\d+)',o)
    if m: return 1000+abs(int(m[1])-int(m[2])),L[1][:150]
    return 5000,' '.join(L)[:220]
FORMS=[('asc','first','n','tern'),('asc','orig','n','tern'),('orig','orig','n','tern'),('asc','last','n','tern'),('asc','first','n','new'),('orig','orig','v','tern'),('orig','pen','v','tern'),('orig','last','n','new'),('orig','first','n','tern'),('orig','orig','n','new'),('asc','first','n','if')]
SP=os.environ.get('SP',',m2,m1').split(',')
if __name__=='__main__':
    for v in sys.argv[1:]:
        r,e=fgen.parse(int(v,16))
        if e: print(v,'unparsed',e); continue
        if not os.path.exists('work/%s/BRIEF.md'%v): subprocess.run(['python3','tools/brief.py',v],capture_output=True,env=ENV)
        best=(99999,''); i=0
        import json
        try: old=json.load(open('work/%s/fscore.json'%v)); best=tuple(old)
        except Exception: pass
        for sp in SP:
            SPLIT=sp; seen=set()
            for f in FORMS:
                try: s=emit(v,r,f)
                except Exception as x: print(v,'emit',f,repr(x)); continue
                if s in seen: continue
                seen.add(s); i+=1; open('work/%s/F%d.cpp'%(v,i),'w').write(s); q=score(v,'F%d'%i)
                if q[0]<best[0]: best=(q[0],i,sp,f,q[1]); open('work/%s/fbest.cpp'%v,'w').write(s); json.dump(best,open('work/%s/fscore.json'%v,'w'))
                if q[0]<=1: break
            if best[0]<=1: break
        print(v,fgen.F[int(v,16)],best,flush=True)
