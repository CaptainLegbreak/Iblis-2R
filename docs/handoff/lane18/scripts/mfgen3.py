#!/usr/bin/env python3
# mfgen.py VA [out] : a protobuf 2.6 generated MergeFrom(const T&) from the original's code (scalars, strings, sub-messages, repeated)
import os as _o,sys as _s;_D='/home/claude/iblis-2r/contrib/families/near';_R=_o.path.abspath(_D+'/../../..');_s.path[:0]=[_D,_R+'/tools'];_o.makedirs(_R+'/work/_near',exist_ok=True)
import sys,re,os,json
0; os.chdir(_R)
from mfseg import parse,F,rd
REG=json.load(open('build/registry.json'))
_t=open('queue/matched/1413E8110/candidate.cpp').read()
HEAD=_t[_t.index('struct CRITICAL_SECTION;'):_t.index('struct IAllocator\n')].rstrip()+'\n\n'
ALLOC=_t[_t.index('struct IAllocator\n'):_t.index('struct ProtoString_Typed')]
STR='''struct ProtoString_Typed
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];
    void Append(const ProtoString_Typed& from)
    {
        sub_000000014005F130(this, from.pData, from.nSize);
    }
};

'''
class Bail(Exception): pass
def cstr(a):
    b=rd(a,400); i=b.find(b'\0'); return b[:i].decode('latin1')
def types(s): return [x for x in re.findall(r'[A-Za-z_]\w*',s) if x not in('const','void','int','unsigned','char','long','bool','float','double','short','__int64','struct','class','enum','signed','__int8')]
class Gen:
    def __init__(s): s.decl={}; s.fwd=set(); s.cls={}; s.stat={}
    def ext(s,a):
        e=REG['data'].get('0x%016X'%a)
        if e and e['name']!='default_instance_' and '::' not in e['text'] and '[' not in e['text'] and e['proto'].endswith('*'):
            s.fwd|=set(types(e['proto'])); s.decl[a]='%s   // 0x%016X'%(e['text'],a); return re.search(r'(\w+)\s*;',e['text'])[1]
        if e and e['name']=='default_instance_':
            s.stat[a]='    static void* default_instance_;   // 0x%016X\n'%a; return 'Default_%X::default_instance_'%a
        n='g_%016X'%a; s.decl[a]='extern void* %s;   // 0x%016X'%(n,a); return n
    def call(s,a,args,member=False,ret='void'):
        """args: list of pointer expressions; returns the call expression"""
        e=REG['functions'].get('0x%016X'%a)
        if e and e['proto'] and e['text'] and e['proto']!='void()' and '<' not in e['proto'] and ' :: ' not in e['proto']:
            m=re.match(r'(.*?)\((.*)\)( const)?$',e['proto']); at=[x.strip() for x in m[2].split(',')] if m[2] else []
            if '::' in e['name']:
                c,f=e['name'].rsplit('::',1); 
                if '::' in c: raise Bail('nested class '+c)
                if len(at)!=len(args)-1: raise Bail('args %X %s'%(a,e['proto']))
                tx=re.sub(r'\b%s::'%c,'',e['text']); s.fwd|=set(types(e['proto']))-{c}
                s.cls[c]=s.cls.get(c,set())|{'    %s   // 0x%016X'%(tx,a)}
                return '((%s*)%s)->%s(%s)'%(c,args[0],f,', '.join(s.cast(t,x) for t,x in zip(at,args[1:])))
            if len(at)!=len(args): raise Bail('args %X %s'%(a,e['proto']))
            s.fwd|=set(types(e['proto'])); s.decl[a]='%s   // 0x%016X'%(e['text'],a)
            return '%s(%s)'%(e['name'],', '.join(s.cast(t,x) for t,x in zip(at,args)))
        if member:
            c='SubMerge_%X'%a; s.cls[c]={'    void sub_%016X(const void* pFrom);   // 0x%016X'%(a,a)+('\n    // iblis: differs called here on the sub-message; the established declaration only takes its address' if e else '')}
            return '((%s*)%s)->sub_%016X(%s)'%(c,args[0],a,args[1])
        n=e['name'] if e and '::' not in e['name'] else 'sub_%016X'%a
        s.decl[a]='%s %s(%s);   // 0x%016X'%(ret,n,', '.join(['void* pTo']+['const void* pFrom']*(len(args)-1)),a)+('\n// iblis: differs called here with its arguments; the established declaration only takes its address' if e else '')
        return '%s(%s)'%(n,', '.join(args))
    def cast(s,t,x):
        if t.endswith('&'): return '*(%s*)%s'%(re.sub(r'^(\w+) const$',r'const \1',t[:-1].strip()),x)
        t=re.sub(r'^(\w+) const\*$',r'const \1*',t)
        return x if t in('void*','const void*','void const*') else '(%s)%s'%(t,x)
RF='D:\\\\jenkins\\\\workspace\\\\diablo2_pipeline\\\\build\\\\3_4_0\\\\package_cache\\\\protobuf_blz\\\\2.6.0.31\\\\include\\\\google\\\\protobuf\\\\repeated_field.h'
def insegs(I,A,j,t,f):
    # RepeatedPtrField<T>::MergeFrom inlined: (first, end, offset, Add, MergeFrom)
    out=[]
    for q in range(j,len(I)-3):
        if I[q].mnemonic=='cmp' and I[q+1].mnemonic=='jne' and re.fullmatch(r'r\w+, r\w+',I[q].op_str):
            L={}
            for k in range(q-6,q):
                for b,n in((t,'T'),(f,'F')):
                    m=re.fullmatch(r'(\w+), \[%s \+ (0x[0-9a-f]+|\d)\]'%b,I[k].op_str)
                    if I[k].mnemonic=='lea' and m: L[m[1]]=(n,int(m[2],0),k)
            a,b=I[q].op_str.split(', ')
            if not(a in L and b in L and L[a][1]==L[b][1] and L[a][0]!=L[b][0]): continue
            e=next((k for k in range(q+2,len(I)) if I[k].mnemonic=='jl' and int(I[k].op_str,16)<I[k].address and I[k-1].mnemonic=='cmp'),None)
            if e is None: continue
            c=[int(i.op_str,16) for i in I[q:e] if i.mnemonic=='call' and i.op_str.startswith('0x')]
            if 0x140a692e0 not in c: continue
            c=c[c.index(0x140a692e0)+1:]
            if len(c)!=2: raise Bail('inlined repeated: calls %s'%[hex(x) for x in c])
            out.append((min(L[a][2],L[b][2]),e+1,L[a][1],c[0],c[1]))
    return out
def gen(v):
    P=parse(v)
    if not P: raise Bail('no check')
    I,A,j,t,f,ln=P; g=Gen(); N=len(I)
    if len(ln)!=1: raise Bail('line')
    # the file name of the check
    file=None
    for i in I[:j]:
        m=re.search(r'\[rip ([+-]) (0x[0-9a-f]+)\]',i.op_str)
        if i.mnemonic=='lea' and m:
            z=cstr(i.address+i.size+(1 if m[1]=='+' else -1)*int(m[2],16))
            if z.endswith('.pb.cc'): file=z
    if not file: raise Bail('file')
    chkn=sum(1 for i in I if i.mnemonic=='call' and i.op_str=='0x140a6bf50')
    segs=insegs(I,A,j,t,f)
    if chkn!=1+len(segs): raise Bail('several checks %d %d'%(chkn,len(segs)))
    skip={k for s in segs for k in range(s[0],s[1])}
    ref=lambda i:(lambda m:i.address+i.size+(1 if m[1]=='+' else -1)*int(m[2],16) if m else None)(re.search(r'\[rip ([+-]) (0x[0-9a-f]+)\]',i.op_str))
    FR=re.compile(r'(\w+), (qword|dword|byte|word) ptr \[%s \+ (0x[0-9a-f]+|\d)\]'%f); TH=re.compile(r'(qword|dword|byte|word) ptr \[%s \+ (0x[0-9a-f]+|\d)\], (\w+)'%t)
    # has-bits offset: the first dword of from that is tested
    H=None
    for q in range(j,N):
        m=re.fullmatch(r'or dword ptr \[%s \+ (0x[0-9a-f]+)\], (0x[0-9a-f]+|\d+)'%t,I[q].mnemonic+' '+I[q].op_str)
        if m: H=int(m[1],16); break
    if H is None:
        for q in range(j,N):
            m=re.fullmatch(r'(e\w\w|r\w+d), dword ptr \[%s \+ (0x10|0x30)\]'%f,I[q].op_str)
            if I[q].mnemonic=='mov' and m: H=int(m[2],16); break
        else: H=0x30
    H=0x10 if 0x10<=H<0x18 else 0x30 if 0x30<=H<0x38 else None
    if H is None: raise Bail('has')
    hb=set(range(H,H+8,4))
    fields=[]; reps=[]; pend=None; tail=None; q=j; msgmut=None; frm=None; chunks=[]
    calls=[k for k in range(j,N) if I[k].mnemonic=='call']
    regs={}; bits=None; loads=[]; g58=None; dflt=None; allocs=0
    lastq=dfl=None
    def lea(i,b): 
        m=re.fullmatch(r'(\w+), \[%s \+ (0x[0-9a-f]+|\d)\]'%b,i.op_str); return m and (m[1],int(m[2],0))
    for q in range(j,N):
        i=I[q]; o=i.op_str; mn=i.mnemonic
        s_=next((s for s in segs if s[0]==q),None)
        if s_: (reps if not fields else fields).append(['repin',s_[2],None,(s_[3],s_[4])]); regs={}
        if q in skip: continue
        if mn=='lea':
            for b,k in((t,'T'),(f,'F')):
                l=lea(i,b)
                if l: regs[l[0]]=(k+'&',l[1])
            if ref(i): regs[o.split(',')[0]]=('G&',ref(i))
            elif not lea(i,t) and not lea(i,f): regs.pop(o.split(',')[0],None)
            continue
        m=re.fullmatch(r'or dword ptr \[%s \+ (0x[0-9a-f]+)\], (0x[0-9a-f]+|\d+)'%t,mn+' '+o)
        if m:
            bits=(int(m[1],16)-H)//4*32+(int(m[2],0)).bit_length()-1; 
            fields.append(['?',None,bits,None]); continue
        if mn in('mov','movzx','movss','movsd','movups'):
            a,b=[x.strip() for x in o.split(',',1)]
            m=FR.fullmatch(o)
            if m:
                off=int(m[3],0)
                for k_ in {'eax':('rax','al'),'rax':('eax','al'),'al':('eax','rax'),'ecx':('rcx','cl'),'rcx':('ecx','cl'),'cl':('ecx','rcx'),'edx':('rdx','dl'),'rdx':('edx','dl'),'dl':('edx','rdx')}.get(a,()): regs.pop(k_,None)
                if off in hb: regs[a]=('H',off)
                else: regs[a]=('F*',off,m[2] if mn!='movss' else 'float' if m[2]=='dword' else 'double'); 
                if mn=='movsd': regs[a]=('F*',off,'double')
                if m[2]=='qword' and off not in hb and mn=='mov': lastq=off; dfl=None
                continue
            m=TH.fullmatch(o)
            if m:
                off=int(m[2],0); r=re.sub(r'^(r\w+)[dwb]$',r'\1',m[3]); r64={'eax':'rax','ecx':'rcx','edx':'rdx','ebx':'rbx','al':'rax','cl':'rcx','dl':'rdx','bl':'rbx'}
                src=regs.get(m[3]) or next((regs[k] for k in regs if r64.get(k,k)==r64.get(m[3],m[3])),None)
                if src and src[0]=='F*' and src[1]==off and fields and fields[-1][0]=='?':
                    fields[-1]=['scalar',off,fields[-1][2],{'qword':8,'dword':4,'byte':1,'word':2}[m[1]] if src[2] not in('float','double') else src[2]]
                continue
            if b in regs: regs[a]=regs[b]
            elif b==t: regs[a]=('T',)
            elif b==f: regs[a]=('F',)
            elif ref(i): regs[a]=('G*',ref(i))
            else:
                m=re.fullmatch(r'qword ptr \[(\w+)(?: \+ (0x[0-9a-f]+|\d))?\]',b)
                if m and m[1] in regs and regs[m[1]][0]=='G*': regs[a]=('G**',regs[m[1]][1],int(m[2] or '0',0)); dfl=regs[a][1:]
                else: regs.pop(a,None)
            continue
        if mn=='call':
            a=int(o,16) if o.startswith('0x') else None
            if a is None: allocs+=1; continue
            rc,rd_,r8=regs.get('rcx'),regs.get('rdx'),regs.get('r8')
            if a in(0x140bb4bd0,0x14156deb0,0x14157aa18): 
                if a==0x14156deb0: break
                continue
            if a==0x140069e00:   # string assign: the value came from from's field
                s=fields[-1]
                if s[0]!='?': raise Bail('string without bit')
                src=[x for x in loads]; 
                off=next((r[1] for r in list(regs.values()) if r[0]=='F*' and r[2]=='qword'),None)
                fields[-1]=['string',None,s[2],None]; fields[-1][1]=lastq; regs={}; continue
            if rc and rc[0]=='T&' and rd_ and rd_[0]=='F&' and rc[1]==rd_[1]:
                if a==0x140a7cde0 and rc[1]==8: tail='meta'
                elif a==0x140a7cde0: raise Bail('metadata at %x'%rc[1])
                else: (reps if not fields else fields).append(['rep',rc[1],None,a])
            elif a==0x14005f130 and rc and rc[0]=='T&' and rc[1]==8 and rd_==('F*',8,'qword'): tail='str'
            elif rc==('T',) and rd_ and rd_[0]=='F*' and rd_[2]=='qword': fields.append(['set',rd_[1],None,a])
            elif rc==('T',) and (not rd_ or True) and msgmut is None: msgmut=a; regs={}; lastq=None; continue
            elif msgmut is not None:
                if dfl is None: raise Bail('no default at %x'%(i.address-v))
                fields.append(['msg',lastq,None,(msgmut,a,dfl)]); msgmut=None
            else: raise Bail('call %x at +%x rc=%s rdx=%s'%(a,i.address-v,rc,rd_))
            regs={}; continue
        if mn in('add','sub','xor','and','shr','shl','movabs'): 
            regs.pop(o.split(',')[0],None)
    return I,A,j,t,f,ln[0],file,H,fields,reps,tail,g

def segs3(v): return True
def emit(v):
    I,A,j,t,f,ln,file,H,fields,reps,tail,g=gen(v)
    if any(x[0]=='?' for x in fields): raise Bail('unknown field kind')
    if not tail: raise Bail('tail')
    # has-bit numbers of the fields that go through a helper: read from the test before them, in code order
    tests=[]; reg=None; sh=0; cur=None
    hb={H:0,H+4:32}; st={}
    order=[]
    r32=lambda r:{'al':'eax','ah':'eaxh','cl':'ecx','dl':'edx','bl':'ebx','rax':'eax','rcx':'ecx','rdx':'edx','rbx':'ebx','sil':'esi','dil':'edi'}.get(r,re.sub(r'^(r\d+)[bwd]?$',r'\1d',r))
    chunks=[]; masks={}
    for q in range(j,len(I)):
        i=I[q]; o=i.op_str; mn=i.mnemonic
        m=re.fullmatch(r'(\w+), dword ptr \[%s \+ (0x[0-9a-f]+)\]'%f,o)
        if mn=='mov' and m and int(m[2],16) in hb: st[r32(m[1])]=(hb[int(m[2],16)],0); continue
        m=re.fullmatch(r'(\w+), (\w+)',o)
        if mn=='mov' and m and r32(m[2]) in st and m[1][0]=='e' or mn=='mov' and m and r32(m[2]) in st and m[1].endswith('d'): st[r32(m[1])]=st[r32(m[2])]; continue
        if mn=='shr' and m and r32(m[1]) in st: b,s=st[r32(m[1])]; st[r32(m[1])]=(b,s+int(m[2],0)); continue
        if mn=='test' and I[q+1].mnemonic=='setne' and I[q+2].mnemonic=='test' and I[q+3].mnemonic=='je':
            m=re.fullmatch(r'(\w+), (\w+)',o); m2=re.fullmatch(r'(\w+), (\w+)',I[q+2].op_str)
            if m and m[1]==m[2] and m[1] in('al','cl','dl','bl') and r32(m[1]) in st and m2 and m2[1]==m[1]:
                b,s=st[r32(m[1])]; order.append(('chunk',b+s,I[q+3].op_str)); order.append(('bit',b+s,I[q+3].op_str)); continue
        if mn=='test' and I[q+1].mnemonic in('je','jns'):
            m=re.fullmatch(r'(\w+), (\w+)',o)
            if m and m[1]==m[2] and r32(m[1]) in st:
                b,s=st[r32(m[1])]
                if m[1] in('al','cl','dl','bl') and I[q+1].mnemonic=='je': order.append(('chunk',b+s,I[q+1].op_str)); continue
                if I[q+1].mnemonic=='jns': order.append(('bit',b+s+(7 if m[1] in('al','cl','dl','bl') else 31),I[q+1].op_str)); continue
            if m and m[2][0].isdigit() and r32(m[1]).replace('h','') in st:
                b,s=st[r32(m[1]).replace('h','')]; k=int(m[2],0)<<(8 if r32(m[1]).endswith('h') else 0)
                if bin(k).count('1')==1: order.append(('bit',b+s+k.bit_length()-1,I[q+1].op_str))
                else: order.append(('chunk',b+s+(k&-k).bit_length()-1,I[q+1].op_str)); masks[(b+s+(k&-k).bit_length()-1)//8]=k<<s
                continue
        if mn=='bt' and m and r32(m[1]) in st: order.append(('bit',st[r32(m[1])][0]+st[r32(m[1])][1]+int(m[2],0),I[q+1].op_str)); continue
        if mn!='test' and m and mn in('mov','lea','movzx','add','sub','xor','and','or') and r32(m[1]) in st: st.pop(r32(m[1]))
    bits=[x[1] for x in order if x[0]=='bit']
    fl=[x for x in fields if x[0] not in('rep','repin')]
    if any(x[0] in('rep','repin') for x in fields): raise Bail('repeated after fields')
    if len(bits)!=len(fl): raise Bail('bits %s fields %s'%(bits,[(x[0],x[1],x[2]) for x in fl]))
    for x,b in zip(fl,bits):
        if x[2] is not None and x[2]!=b: raise Bail('bit mismatch %s %s'%(x,b))
        x[2]=b
    ch=[x[1]//8 for x in order if x[0]=='chunk']
    # source
    n='%016X'%v; C='Message_'+n; L=[]; mem=[(0,8,'unsigned char head[8];')]
    mem+= [(8,8,'unsigned char internal_metadata[8];')] if tail=='meta' else [(8,0x28,'ProtoString_Typed field_8;')]
    nw=max([b//32 for b in bits] or [0])+1
    mem.append((H,4*nw,'unsigned int has_bits;' if nw==1 else 'unsigned int has_bits[%d];'%nw))
    size={8:'unsigned long long',4:'unsigned int',1:'unsigned char',2:'unsigned short','float':'float','double':'double'}
    sz={'float':4,'double':8}
    uses=any(x[0]=='string' for x in fl); helpers=[]; body=[]
    incls=''
    for k,off,_,a in reps:
        if k=='repin':
            R='RepeatedField_%X_%X'%(v,off); add,mrg=a; mem.append((off,0x18,'%s f_%X;'%(R,off))); body.append('    f_%X.MergeFrom(from.f_%X);'%(off,off))
            rs=g.call(0x140a692e0,['this','current_size_ + other.current_size_'])
            e=REG['functions'].get('0x%016X'%add); ad=g.call(add,['this'],ret='void*')
            e=REG['functions'].get('0x%016X'%mrg); T=None
            if e and e['proto'] and '::' in e['name']:
                m2=re.fullmatch(r'void\((?:const )?(\w+)(?: const)?&\)',e['proto']); T=m2 and m2[1]
            if T:
                c,fn=e['name'].rsplit('::',1); g.fwd|={T}-{c}; g.cls[c]=g.cls.get(c,set())|{'    %s   // 0x%016X'%(re.sub(r'\b%s::'%c,'',e['text']),mrg)}
                ge='const %s& Get(int nIndex) const { return *static_cast<%s*>(elements_[nIndex]); }'%(T,T); st_='((%s*)%s)->%s(other.Get(i));'%(c,ad,fn)
            else: ge='const void* Get(int nIndex) const { return elements_[nIndex]; }'; st_=g.call(mrg,[ad,'other.Get(i)'],member=True)+';'
            incls+='''// google::protobuf::RepeatedPtrField<T> (2.6), its MergeFrom inlined here.
struct %s
{
    void** elements_;               // 0x00
    int current_size_;              // 0x08
    int allocated_size_;            // 0x0C
    int total_size_;                // 0x10

    %s

    void MergeFrom(const %s& other)
    {
#line 923 "%s"
        GOOGLE_CHECK_NE(&other, this);
        %s;
        for (int i = 0; i < other.current_size_; i++)
        {
            %s
        }
    }
};

'''%(R,ge,R,RF,rs,st_)
            continue
        mem.append((off,0x18,'unsigned char f_%X[0x18];'%off)); body.append('    '+g.call(a,['&f_%X'%off,'&from.f_%X'%off])+';')
    dfs={}
    out={}
    for k,off,b,a in fl:
        nm='f_%X'%off
        if k=='scalar':
            mem.append((off,sz.get(a,a),'%s %s;'%(size[a],nm)))
            helpers.append('    void set_%X(%s value) { has_bits[%d] |= 0x%Xu; %s = value; }'%(off,size[a],b//32,1<<b%32,nm)); st_='set_%X(from.%s);'%(off,nm)
        elif k=='string':
            mem.append((off,8,'ProtoString_1413B9650* %s;'%nm))
            helpers.append("""    void set_%X(ProtoString_1413B9650* pValue)
    {
        has_bits[%d] |= 0x%Xu;
        if (%s == g_0000000141DEAF58)
        {
            %s = new (GetAllocator()->Allocate(sizeof(ProtoString_1413B9650), 0x10)) ProtoString_1413B9650();
        }
        ProtoString_1413B9650* pString = %s;
        if (pString != pValue)
        {
            sub_0000000140069E00(pString, pValue->pData, pValue->nSize);
        }
    }"""%(off,b//32,1<<b%32,nm,nm,nm)); st_='set_%X(from.%s);'%(off,nm)
        elif k=='set':
            mem.append((off,8,'void* %s;'%nm)); st_=g.call(a,['this','from.%s'%nm])+';'
        else:
            mut,mrg,(dg,doff)=a; mem.append((off,8,'void* %s;'%nm)); G=g.ext(dg); D='Default_%X'%dg; dfs.setdefault(dg,set()).add(doff)
            e=REG['functions'].get('0x%016X'%mrg); T=None
            if e and e['proto'] and '::' in e['name']:
                m2=re.fullmatch(r'void\((?:const )?(\w+)(?: const)?(&|\*)\)',e['proto']); T=m2 and m2[1]; ref_=m2 and m2[2]
            if not T: T,ref_='void','*'
            if ref_=='&':
                helpers.append('    const %s& get_%X() const { return %s ? *(const %s*)%s : *(const %s*)((%s*)%s)->f_%X; }'%(T,off,nm,T,nm,T,D,G,doff)); arg='from.get_%X()'%off
                c,fn=e['name'].rsplit('::',1); g.fwd|={T}-{c}; g.cls[c]=g.cls.get(c,set())|{'    %s   // 0x%016X'%(re.sub(r'\b%s::'%c,'',e['text']),mrg)}
                st_='((%s*)%s)->%s(%s);'%(c,g.call(mut,['this'],ret='void*'),fn,arg)
            else:
                helpers.append('    const void* get_%X() const { return %s ? %s : ((%s*)%s)->f_%X; }'%(off,nm,nm,D,G,doff))
                st_=g.call(mrg,[g.call(mut,['this'],ret='void*'),'from.get_%X()'%off],member=True)+';'
        helpers.insert(0,'    bool has_%X() const { return (has_bits[%d] & 0x%Xu) != 0; }'%(off,b//32,1<<b%32))
        out.setdefault(b//8,[]).append((off,st_))
    for c in sorted(out):
        ind='    '
        if c in ch: body.append('    if (from.has_bits[%d] & 0x%Xu)\n    {'%(c//4,masks.get(c,0xff<<8*(c%4)))); ind='        '
        for off,st_ in out[c]: body.append('%sif (from.has_%X())\n%s{\n%s    %s\n%s}'%(ind,off,ind,ind,st_,ind))
        if c in ch: body.append('    }')
    if tail=='meta': body.append('    '+g.call(0x140a7cde0,['&internal_metadata','&from.internal_metadata'])+';')
    else: body.append('    field_8.Append(from.field_8);')
    if nw==1: helpers=[x.replace('has_bits[0]','has_bits') for x in helpers]; body=[x.replace('has_bits[0]','has_bits') for x in body]
    mem.sort(); s='struct %s\n{\n'%C; at=0; seen=set()
    for off,z,d in mem:
        if off in seen: raise Bail('two fields at %x'%off)
        seen.add(off)
        if off<at: raise Bail('overlap at %x'%off)
        if off>at: s+='    unsigned char pad_%X[0x%X];\n'%(at,off-at)
        s+='    %-44s// 0x%02X\n'%(d,off); at=off+z
    s+='\n'+'\n'.join(helpers)+'\n\n    void MergeFrom(const %s& from);\n};\n\n'%C
    h=HEAD+(ALLOC if uses else '')+(STR if tail=='str' else '')
    for dg,o in dfs.items():
        x='struct Default_%X\n{\n'%dg; at=0
        for y in sorted(o):
            if y>at: x+='    unsigned char pad_%X[0x%X];\n'%(at,y-at)
            x+='    void* f_%X;\n'%y; at=y+8
        h+=x+g.stat.get(dg,'')+'};\n\n'
    known=set(re.findall(r'\bstruct (\w+)\s*\n\{',h))|{'CRITICAL_SECTION'}
    for x in sorted((g.fwd|set(g.cls))-known): h+='struct %s;\n'%x
    for c,ms in sorted(g.cls.items()): h+='struct %s\n{\n%s\n};\n'%(c,'\n'.join(sorted(ms)))
    dc=[d for a,d in sorted(g.decl.items()) if d.split('   //')[0] not in h]
    h+='\n'.join(dc)+'\n\n'
    if dfs or any(x[0]=='repin' for x in reps): h='// iblis: std:c++17\n'+h   # the sub-message is fetched before the argument is read
    s=h+incls+s+'// protobuf\'s generated MergeFrom: takes every field that is set in the other message.\n// 0x%s\nvoid %s::MergeFrom(const %s& from)\n{\n#line %d "%s"\n    GOOGLE_CHECK_NE(&from, this);\n%s\n}\n'%(n,C,C,ln,file.replace('\\','\\\\'),'\n'.join(body))
    s=s.replace('g_0000000141F2E6B8','g_DefaultAllocator').replace('g_0000000141F2E780','g_pAllocator')
    s=re.sub(r'(struct ProtoString_1413B9650\s*\{\s*char\* pData;\s*unsigned long long nSize;\s*)unsigned long long nCapacity;',r'\1unsigned long long nCapacity : 63;\n    unsigned long long bInline : 1;             // set: pData is the local buffer',s)
    s=re.sub(r'(pData = aInline;\s*)nCapacity = 0x800000000000000FULL;',r'\1nCapacity = 15;\n        bInline = 1;',s)
    k=s.index('struct ProtoString_ProtoMerge'); e=s.index('struct LogMessage_ProtoMerge')
    if segs3(v):
        s=s[:k]+s[k:e].replace('unsigned long long nCapacity;','unsigned long long nCapacity : 63;\n    unsigned long long bInline : 1;             // set: pData is the local buffer').replace('nCapacity = 0x800000000000000full;','nCapacity = 15;\n        bInline = 1;').replace('(long long)nCapacity >= 0','!bInline')+s[e:]
    s=s.replace('unsigned int has_bits; ','unsigned int has_bits[1]; ')
    s=re.sub(r'\bhas_bits\b(?!\[)','has_bits[0]',s)
    return s
if __name__=='__main__':
    v=int(sys.argv[1],16)
    try: s=emit(v)
    except Bail as e: print('%X BAIL %s'%(v,e)); sys.exit(1)
    os.makedirs('work/%X'%v,exist_ok=True); open('work/%X/%s.cpp'%(v,sys.argv[2] if len(sys.argv)>2 else 'g0'),'w').write(s); print('%X ok'%v)
