"""pbparse.py <VA> [--try]: drafts a protobuf 2.6 MergePartialFromCodedStream (regular or lite; alone or wrapped in its
ReadMessageNoVirtual) from its code: inline and called accessors, inline `new`, sub-readers called or inlined, packed
fields, enums, extension ranges."""
import os,re,subprocess,sys
R=os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); os.chdir(R); sys.path.insert(0,R+'/tools')
import pbgen
va=sys.argv[1].upper().replace('0X','').lstrip('0'); VA=int(va,16); ins=pbgen.code(VA)
opt=lambda n:n in sys.argv
def bad(m,a=VA): raise SystemExit('ValueError: %s at 0x%X'%(m,a))
IMM=r'(0x[0-9a-f]+|\d+)'; H=lambda s:int(s,0)
calls=[x[2] for x in ins if x[1]=='call']
first=next(i for i,x in enumerate(ins) if x[1]=='call' or x[1]=='cmp')
def constreg(b):
    q=re.match(r'(r\d+)b$',b); d=q.group(1)+'d' if q else {'cl':'ecx','dl':'edx','bl':'ebx','sil':'esi','dil':'edi','bpl':'ebp','al':'eax'}.get(b)
    for (_,n,o) in ins:
        m=re.match(r'%s, (0x[0-9a-f]+|\d+)$'%d,o) if d else None
        if n=='mov' and m: return m.group(1)
        m=re.match(r'%s, \[(\w+) \+ (0x[0-9a-f]+|\d+)\]$'%d,o) if d else None
        if n=='lea' and m: return m.group(2)
    return None
ins=[(a,m,(lambda x:x[0]+', '+(constreg(x[1]) or x[1]))(o.split(', ')) if m=='cmp' and re.match(r'(byte ptr \[rax( \+ 1)?\]), [a-z]\w*$',o) else o) for (a,m,o) in ins]
wrapped=False
def saved(r,upto=40):
    return next((o.split(',')[0] for (_,n,o) in ins[:upto] if n=='mov' and re.match(r'r\w+, %s$'%r,o)),None)
A,B=saved('rcx'),saved('rdx')
k90=next((i for i,x in enumerate(ins) if x[2]=='0x140a6ae90'),None); ktag=next((i for i,x in enumerate(ins) if x[2]=='0x140a6b080'),None)
if ktag is None: bad('no ReadTag')
wrapped=k90 is not None and k90<ktag
T,I=(B,A) if wrapped else (A,B)
if not T or not I: bad('this/input registers: %s %s'%(T,I))
lite='0x140a7c0b0' in calls
SKIP=0x140A7C0B0 if lite else 0x140A6C870
def lead(i,n,reg): # last definition of reg before instr i
    for (a,m,o) in reversed(ins[max(0,i-n):i]):
        if m in('mov','lea','xor','movsxd') and (o.startswith(reg+',') or o.startswith({'rcx':'ecx','rdx':'edx','r8':'r8d','r9':'r9d'}[reg]+',')): return m,o.split(',',1)[1].strip()
        if m=='call': return None,None
    return None,None
def thisoff(o):
    m=re.search(r'\[%s \+ %s\]'%(T,IMM),o); return H(m.group(1)) if m else None
fields=[]; tag=None; ptr=None; start=0; limit=not wrapped; insub=False; ext=None; hb=None; unk=None; default=None; mode64=None; used=set(); alloc=None
if wrapped: start=k90+1
def setbit(lo,hi):
    for (a,m,o) in ins[lo:hi]:
        if m=='or' and thisoff(o) is not None and o.startswith('dword'): 
            x=o.split(',')[1].strip(); return thisoff(o),(H(x) if re.match(IMM+'$',x) else None)
    return None,None
def add(**k):
    global ptr,fstart
    k['tag']=tag; fields.append(k); ptr=None
last=start
i=start-1
while i+1<len(ins):
    i+=1; a,m,o=ins[i]
    if m=='cmp':
        x=re.match(r'(?:edx|byte ptr \[rax\]), '+IMM+'$',o)
        if x: tag=H(x.group(1))
        x=re.match(r'byte ptr \[rax \+ 1\], '+IMM+'$',o)
        if x and tag is not None: tag=(tag&0x7f)|(H(x.group(1))<<7)
    if m!='call': continue
    if not o.startswith('0x'):
        if 'rax + 8]' in o:
            _,sz=lead(i,8,'rdx'); 
            if sz and re.match(IMM+'$',sz): alloc=(H(sz),i)
            continue
        if o=='qword ptr [rax]' : bad('oneof or virtual destructor',a)
        if lite: continue
        bad('indirect call '+o,a)
    t=H(o)
    if a in used: continue
    if t in(0x140A6B080,0x140BB4BD0): continue
    if t==SKIP:
        _,x=lead(i,6,'r8'); 
        if not lite:
            unk=thisoff(x or ''); 
            if unk is None:
                unk=next((thisoff(oo) for (_,mm,oo) in reversed(ins[max(0,i-20):i]) if mm=='lea' and oo.startswith('r8, [%s +'%T)),None)
        continue
    if t==0x140AB2A90:
        back=ins[max(0,i-16):i]
        q=next(k for k,(_,mm,oo) in enumerate(back) if mm=='lea' and re.match(r'e\w+, \[rdx - ',oo))
        lo=next(-H(re.search(r'- '+IMM+r'\]',oo).group(1)) for (_,mm,oo) in back if mm=='lea' and re.match(r'e\w+, \[rdx - ',oo)); hi=next(H(oo.split(',')[1]) for (_,mm,oo) in back[q:] if mm=='cmp' and re.match(r'e\w+, ',oo))
        g=next(((aa,H(re.search(r'rip ([+-]) '+IMM,oo).group(2))*(1 if '+' in oo else -1),k) for k,(aa,mm,oo) in enumerate(back) if mm=='mov' and oo.startswith('r9, qword ptr [rip')),None)
        if g: default=ins[max(0,i-16)+g[2]+1][0]+g[1]
        ext=(-lo,-lo+hi+1); continue
    if t in(0x140A6AFF0,0x140A6B230,0x140A6AE90) and ptr is not None: 
        if t==0x140A6AE90: insub=True
        continue
    if t==0x140A93B50:
        if fields and fields[-1]['kind'] in('string','rstring'): fields[-1]['verify']=True
        continue
    mc,rc=lead(i,7,'rcx'); md,rd=lead(i,7,'rdx')
    # enum / inline varints
    if t in(0x140A6AFF0,0x140A6B230):
        j=next((k for k in range(i+1,min(len(ins),i+60)) if ins[k][1]=='call' and ins[k][2]=='0x140a7d050'),None)
        if j is not None and not any(ins[k][1]=='call' and ins[k][2] not in('0x140a6aff0','0x140a6b230','0x140a7d050') for k in range(i+1,j)):
            f=pbgen.enum_field(ins,i,j,T,tag); tag=f['tag']
            for k in range(i,j+1): used.add(ins[k][0])
            add(kind='enum',off=f['off'],hb=f['word'],bit=f['bit'],valid=f['valid'],size=4); continue
        if t==0x140A6B230:
            back=ins[max(0,i-14):i]; after=ins[i+1:i+14]
            lea=[thisoff(oo) for (_,mm,oo) in back if mm=='lea' and oo.startswith('rdx, [%s + '%T)]
            w,b=setbit(i+1,min(len(ins),i+14))
            if lea and w is not None: add(kind='UInt64',off=lea[-1],hb=w,bit=b,size=8); continue
            bs=[thisoff(oo) for (_,mm,oo) in after if mm=='mov' and oo.startswith('byte ptr [%s + '%T) and oo.endswith('l')]
            if bs and any(mm=='setne' for (_,mm,oo) in after): add(kind='Bool',off=bs[0],hb=w,bit=b,size=1); continue
            qs=[thisoff(oo) for (_,mm,oo) in after if mm=='mov' and re.match(r'qword ptr \[%s \+ %s\], r'%(T,IMM),oo)]
            if qs: add(kind='SInt64' if any(mm in('neg','xor') and 'al' not in oo.split(',')[0] for (_,mm,oo) in after[:7]) else 'Int64',off=qs[0],hb=w,bit=b,size=8); continue
            ds=[thisoff(oo) for (_,mm,oo) in after if mm=='mov' and re.match(r'dword ptr \[%s \+ %s\], e'%(T,IMM),oo)]
            if ds: add(kind='Int32',off=ds[0],hb=w,bit=b,size=4); continue
        bad('varint read',a)
    if t in(0x140711F50,0x140753F60,0x14071FC60,0x140A6C3F0):
        off=thisoff(rd or '')
        if off is None and t in(0x140753F60,0x140A6C3F0):
            off=next((thisoff(oo) for (_,mm,oo) in ins[i+1:i+11] if mm in('movss','movsd') and thisoff(oo) is not None and oo.startswith(('dword','qword'))),None)
            w,b=setbit(i+1,min(len(ins),i+12))
            if off is not None and w is not None: add(kind='Float' if t==0x140753F60 else 'DoubleT',off=off,hb=w,bit=b,size=4 if t==0x140753F60 else 8); continue
        if off is None: bad('scalar without field',a)
        w,b=setbit(i+1,min(len(ins),i+7))
        cs=next((oo for (_,mm,oo) in ins[i+1:i+6] if mm=='mov' and re.match(r'dword ptr \[%s \+ %s\], %s$'%(T,IMM,IMM),oo)),None)
        if w is None and cs and ptr is not None and ptr['how']=='acc':
            clr=ptr['fn']; add(kind={0x140711F50:'UInt32',0x140753F60:'Fixed32',0x14071FC60:'Int32o',0x140A6C3F0:'Double'}[t],off=off,hb=None,bit=0,size=8 if t==0x140A6C3F0 else 4,clear=clr,case=thisoff(cs)); continue
        if w is None: bad('scalar without has-bit (oneof)',a)
        add(kind={0x140711F50:'UInt32',0x140753F60:'Fixed32',0x14071FC60:'Int32o',0x140A6C3F0:'Double'}[t],off=off,hb=w,bit=b,size=8 if t==0x140A6C3F0 else 4); continue
    if rc==T and mc=='mov' and ptr is None: ptr=dict(how='acc',fn=t,at=i); continue
    if mc=='lea' and thisoff(rc or '') is not None: ptr=dict(how='add',fn=t,off=thisoff(rc),at=i); continue
    if rc=='rax' and alloc and ptr is None and t not in(0x140A7CB80,0x140A7CC30): 
        off=next((thisoff(oo) for (_,mm,oo) in ins[i+1:i+9] if mm=='mov' and re.match(r'qword ptr \[%s \+ %s\], r'%(T,IMM),oo)),None)
        if off is None: bad('inline new without a store',a)
        w=b=None
        for k in range(alloc[1],max(0,alloc[1]-26),-1):
            if ins[k][1]=='or' and thisoff(ins[k][2]) is not None:
                w=thisoff(ins[k][2]); x=ins[k][2].split(',')[1].strip(); b=H(x) if re.match(IMM+'$',x) else None; break
        ptr=dict(how='new',fn=t,off=off,size=alloc[0],hb=w,bit=b,at=i); alloc=None; continue
    if insub and ptr is not None: # inlined ReadMessageNoVirtual: this is the message's own merge
        add(kind='msg',ptr=ptr,merge=t,**{k:ptr.get(k) for k in('off','hb','bit')}); insub=False; continue
    if rc==I and t in(0x140A7CB80,0x140A7CC30):
        nm='String' if t==0x140A7CB80 else 'Bytes'
        if ptr is not None:
            add(kind='rstring' if ptr['how']=='add' else 'string',rd=nm,ptr=ptr,off=ptr.get('off'),hb=None,bit=None,verify=False); alloc=None; continue
        lo=max(0,i-34); off=next((thisoff(oo) for (_,mm,oo) in reversed(ins[lo:i]) if mm=='mov' and re.match(r'(rdx|r\w+), qword ptr \[%s \+ '%T,oo)),None)
        if off is None: bad('string field',a)
        w=b=None
        for k in range(i,lo,-1):
            if ins[k][1]=='or' and thisoff(ins[k][2]) is not None:
                w=thisoff(ins[k][2]); x=ins[k][2].split(',')[1].strip(); b=H(x) if re.match(IMM+'$',x) else None; break
        add(kind='string',rd=nm,ptr=None,off=off,hb=w,bit=b,verify=False,size=8); alloc=None; continue
    m9,r9=lead(i,7,'r9')
    if m9=='lea' and thisoff(r9) is not None and lead(i,7,'r8')[1]==I:
        off=thisoff(r9); f=next((f for f in fields if f['kind']=='prim' and f['off']==off),None)
        if f is None: f=dict(kind='prim',off=off,hb=None,bit=None,tag=None); fields.append(f)
        f['rep']=t; f['reptag']=tag; f['argtag']=H(rd) if rd and re.match(IMM+'$',rd) else None; continue
    if rc==I and md=='lea' and thisoff(rd) is not None:
        off=thisoff(rd); f=next((f for f in fields if f['kind']=='prim' and f['off']==off),None)
        if f is None: f=dict(kind='prim',off=off,hb=None,bit=None,tag=None); fields.append(f)
        f['pk']=t; f['pktag']=tag; continue
    if rc==I and ptr is not None:
        add(kind='msg',ptr=ptr,reader=t,**{k:ptr.get(k) for k in('off','hb','bit')}); continue
    bad('call to 0x%X (rcx=%s rdx=%s)'%(t,rc,rd),a)
if not fields: bad('no fields')
exp=[H(o.split(',')[1]) for (_,n,o) in ins if n=='cmp' and o.startswith('byte ptr [rax], ')]
for f in fields:
    if f['kind']=='prim':
        if 'rep' not in f or 'pk' not in f: bad('repeated primitive with one reader, +0x%X'%f['off'])
        EC=[H(oo.split(', ')[1]) for (_,mm,oo) in ins if mm=='cmp' and re.match(r'edx, '+IMM+'$',oo)]
        n=(f['argtag'] or f['pktag'] or f['reptag'] or 0)>>3; un=[x for x in EC if x>>3==n and x&7 in(0,1,5)]
        if not n or n<<3|2 not in EC or not un: bad('packed pair of field %d not found in %s'%(n,EC))
        pt,rt=n<<3|2,un[0]; f['pktag'],f['reptag']=pt,rt; f['packed']=(f['argtag']&7)==2 if f['argtag'] else EC.index(pt)<EC.index(rt)
        f['tag'],f['alt']=(pt,rt) if f['packed'] else (rt,pt); f['argtag']=f['argtag'] or f['tag']
    if f['tag'] is None: bad('no tag for a %s'%f['kind'])
    if f['kind']=='msg' and f['ptr']['how']=='acc' and f['off'] is None:
        try: w,b,off=pbgen.accessor(f['ptr']['fn']); f.update(hb=w,bit=b,off=off)
        except ValueError:
            pass
    if f['kind']=='string' and f['ptr'] and f['off'] is None:
        try: w,b,off=pbgen.accessor(f['ptr']['fn']); f.update(hb=w,bit=b,off=off)
        except ValueError: pass
S=sorted(fields,key=lambda f:f['tag']>>3)
nums=[f['tag']>>3 for f in S]
if len(set(nums))!=len(nums): bad('a field number twice: %s'%nums)
hbs=[f['hb'] for f in fields if f['hb'] is not None]
HB=0x30 if lite else (0x38 if ext else 0x10)
nw=(max(hbs)-HB)//4+1 if hbs else 1
if nw<1 or nw>4: bad('has-bits at %s'%hbs)
for k,f in enumerate(S):
    if f['bit'] is None: f['bit']=1<<(k%32); f['hb']=f['hb'] or HB+4*(k//32)
G='::google::protobuf::'; W=G+'internal::WireFormatLite::'
CT={'UInt32':'uint32','Fixed32':'uint32','Int32':'int32','Int32o':'int32','UInt64':'uint64','Int64':'int64','SInt64':'int64','Bool':'bool','Double':'double','Float':'float','DoubleT':'double'}
decl=[]; dm='// iblis: differs declared with the types this parser uses (protobuf\'s own), as protoc calls it'
def ctor(a):
    e=pbgen.consistency.registry()['functions'].get(pbgen.va_key(a)); n=(e or {}).get('name') or ''
    q=n.split('::'); return q[-1] if len(q)>1 and q[-1]==q[-2] else None
def method(a):
    e=pbgen.consistency.registry()['functions'].get(pbgen.va_key(a)); q=((e or {}).get('name') or '').split('::')
    return q[-2] if len(q)==2 and q[1]=='MergePartialFromCodedStream' else None
CLS={}
def member(a,arg='this',ret='void*'):
    '''Call of an accessor under the name the tree gave it (Class::Method), or None.'''
    e=pbgen.consistency.registry()['functions'].get(pbgen.va_key(a)); q=((e or {}).get('name') or '').split('::')
    if len(q)!=2 or q[0]==q[1]: return None
    CLS.setdefault(q[0],{})[a]='    %s %s();   // 0x%016X\n    %s'%(ret,q[1],a,dm)
    return 'reinterpret_cast<%s*>(%s)->%s()'%(q[0],arg,q[1])
def D(text,a): decl.append('%s;   // 0x%016X'%(text,a)); decl.append(dm)
CASE=set(); RPT=set(); mem=[]; meth=[]; read={}; types=[]
INP=G+'io::CodedInputStream* input'
seen=set()
for f in S:
    n=f['tag']>>3; nm='field%d'%n; f['nm']=nm; k=f['kind']; idx=(f['hb']-HB)//4 if f['hb'] is not None else 0
    sh='    inline void set_has_%s() { _has_bits_[%d] |= 0x%08xu; }'%(nm,idx,f['bit'])
    if k in CT:
        t=G+CT[k] if k not in('Bool','Double','Float','DoubleT') else CT[k]; mem.append((f['off'],f['size'],'%s %s_;'%(t,nm))); meth.append(sh)
        if k in('Float','DoubleT'):
            rf,rt=(0x140753F60,'uint32') if k=='Float' else (0x140A6C3F0,'uint64')
            if rf not in seen: seen.add(rf); D('bool sub_%016X(%s, %s%s* value)'%(rf,INP,G,rt),rf)
            if k not in seen: seen.add(k); decl.append('static __forceinline bool Read%s(%s, %s* value)\n{\n    %s%s temp;\n    if (!sub_%016X(input, &temp)) return false;\n    *value = %sDecode%s(temp);\n    return true;\n}'%(CT[k].capitalize(),INP,CT[k],G,rt,rf,W,CT[k].capitalize()))
            f['do']=['(Read%s(input, &pThis->%s_))'%(CT[k].capitalize(),nm)]; f['has']=True; continue
        fn={'UInt32':0x140711F50,'Fixed32':0x140753F60,'Int32o':0x14071FC60,'Double':0x140A6C3F0}.get(k)
        if fn:
            if fn not in seen: seen.add(fn); decl.append('bool sub_%016X(%s, %s* value);   // 0x%016X'%(fn,INP,t,fn))
            f['do']=['(sub_%016X(input, &pThis->%s_))'%(fn,nm)]
        else: f['do']=['((%sReadPrimitive<\n                   %s, %sTYPE_%s>(\n                 input, &pThis->%s_)))'%(W,t,W,k.upper(),nm)]
        f['has']=True
        if f.get('clear'):
            meth.pop(); c=f['clear']
            if c not in seen: seen.add(c); D('void sub_%016X(void* pMessage)'%c,c)
            f['pre']='pThis->clear_%s();'%nm; meth.append('    inline void clear_%s() { sub_%016X(this); }'%(nm,c)); meth.append('    inline void set_has_%s() { _oneof_case_ = %d; }'%(nm,n)); CASE.add(f['case'])
    elif k=='enum':
        E='Enum%d_%s'%(n,va); types.append('enum %s {\n%s\n};\ninline bool %s_IsValid(int value) {\n  switch(value) {\n%s\n      return true;\n    default:\n      return false;\n  }\n}'%(E,',\n'.join('  %s_%d = %d'%(E,v,v) for v in f['valid']),E,'\n'.join('    case %d:'%v for v in f['valid'])))
        mem.append((f['off'],4,'%s %s_;'%(E,nm))); meth.append(sh); f['E']=E
        meth.append('    inline void set_%s(%s value) { assert(%s_IsValid(value)); set_has_%s(); %s_ = value; }'%(nm,E,E,nm,nm))
    elif k=='string':
        if f['off'] is not None: mem.append((f['off'],8,'%sstring* %s_;'%(G,nm)))
        if f['ptr']:
            fn=f['ptr']['fn']
            if f['ptr']['how']!='acc': bad('string through '+f['ptr']['how'])
            if fn not in seen: seen.add(fn); D('%sstring* sub_%016X(void* pMessage)'%(G,fn),fn)
            meth.append('    inline %sstring* mutable_%s() { return sub_%016X(this); }'%(G,nm,fn))
        else:
            meth+=[sh,'    inline %sstring* mutable_%s() {'%(G,nm),'      set_has_%s();'%nm,'      if (%s_ == &%sinternal::GetEmptyStringAlreadyInited()) {'%(nm,G),'        void* pMemory = GetAllocator()->Allocate(sizeof(%sstring), 16);'%G,'        %s_ = pMemory == NULL ? NULL : new (pMemory) %sstring;'%(nm,G),'      }','      return %s_;'%nm,'    }']
        meth.append('    inline const %sstring& %s() const { return *%s_; }'%(G,nm,nm))
        f['do']=['%sRead%s(\n                input, pThis->mutable_%s())'%(W,f['rd'],nm)]
        if f['verify']: f['do'].append('%sinternal::WireFormat::VerifyUTF8StringNamedField(\n            pThis->%s(), %sinternal::WireFormat::PARSE, "%s")'%(G,nm,G,nm))
    elif k=='rstring':
        fn=f['ptr']['fn']; mem.append((f['off'],0x18,'%sRepeatedPtrField< %sstring> %s_;'%(G,G,nm)))
        if fn not in seen: seen.add(fn); D('%sstring* sub_%016X(void* pField)'%(G,fn),fn)
        meth+=['    inline %sstring* add_%s() { return sub_%016X(&%s_); }'%(G,nm,fn,nm),'    inline int %s_size() const { return %s_.size(); }'%(nm,nm),'    inline const %sstring& %s(int index) const { return %s_.Get(index); }'%(G,nm,nm)]
        f['do']=['%sRead%s(\n                input, pThis->add_%s())'%(W,f['rd'],nm)]
        if f['verify']: f['do'].append('%sinternal::WireFormat::VerifyUTF8StringNamedField(\n            pThis->%s(pThis->%s_size() - 1), %sinternal::WireFormat::PARSE, "%s")'%(G,nm,nm,G,nm))
        f['loop']=True
    elif k=='msg':
        fn=f.get('merge') or f['reader']; M='Msg_%X'%fn
        X=method(fn) if f.get('merge') and fn!=VA else None
        if X:
            M=X
            if M not in seen: seen.add(M); decl.append('struct %s\n{\n    bool MergePartialFromCodedStream(%s);   // 0x%016X\n};'%(X,INP,fn))
        if M not in seen:
            seen.add(M)
            if f.get('merge'):
                if fn==VA: decl.append('bool sub_%016X(void* pThis, %s);'%(fn,INP))
                else: D('bool sub_%016X(void* pThis, %s)'%(fn,INP),fn)
                decl.append('struct %s\n{\n    bool MergePartialFromCodedStream(%s)\n    {\n        return sub_%016X(this, input);\n    }\n};'%(M,INP,fn))
            else: decl.append('struct %s;'%M); D('bool sub_%016X(%s, %s* value)'%(fn,INP,M),fn)
        p=f['ptr']; g=p['fn']
        if p['how']=='acc':
            if f['off'] is not None: mem.append((f['off'],8,'%s* %s_;'%(M,nm)))
            call=member(g)
            if g not in seen:
                seen.add(g)
                if not call: D('void* sub_%016X(void* pMessage)'%g,g)
            meth.append('    inline %s* mutable_%s() { return static_cast<%s*>(%s); }'%(M,nm,M,call or 'sub_%016X(this)'%g)); get='mutable_%s()'%nm
        elif p['how']=='add':
            mem.append((f['off'],0x18,'%sRepeatedPtrField< %s> %s_;'%(G,M,nm)))
            call=member(g,'&%s_'%nm)
            if g not in seen:
                seen.add(g)
                if not call: D('void* sub_%016X(void* pField)'%g,g)
            meth.append('    inline %s* add_%s() { return static_cast<%s*>(%s); }'%(M,nm,M,call or 'sub_%016X(&%s_)'%(g,nm))); get='add_%s()'%nm; f['loop']=True
        else:
            mem.append((f['off'],8,'%s* %s_;'%(M,nm)))
            CN=ctor(g)
            if g not in seen:
                seen.add(g)
                if CN: decl.append('struct %s\n{\n    %s();   // 0x%016X\n    char aBody[0x%X];\n};'%(CN,CN,g,p['size']))
                else: D('void* sub_%016X(void* pMessage)'%g,g)
            mk='reinterpret_cast<%s*>(new (pMemory) %s)'%(M,CN) if CN else 'static_cast<%s*>(sub_%016X(pMemory))'%(M,g)
            meth+=[sh,'    inline %s* mutable_%s() {'%(M,nm),'      set_has_%s();'%nm,'      if (%s_ == NULL) {'%nm,'        void* pMemory = GetAllocator()->Allocate(0x%X, 16);'%p['size'],'        %s_ = pMemory == NULL ? NULL : %s;'%(nm,mk),'      }','      return %s_;'%nm,'    }']; get='mutable_%s()'%nm
        f['do']=['%sReadMessageNoVirtual(\n                input, pThis->%s)'%(W,get) if f.get('merge') else 'sub_%016X(input, pThis->%s)'%(fn,get)]
    elif k=='prim':
        pr=pbgen.REPREADERS.get(f['rep']) or pbgen.REPREADERS.get(f['pk']); et=pr[1] if pr else {5:G+'uint32',1:G+'uint64'}.get((f['reptag'] or 0)&7,G+'uint32')
        if f['pk']==0x14118F600: et=G+'uint64'
        RF='%sRepeatedField< %s>'%(G,et); mem.append((f['off'],0x10,'%s %s_;'%(RF,nm)))
        for x,sg in((f['rep'],'int tag_size, %suint32 tag, %s, %s* values'%(G,INP,RF)),(f['pk'],'%s, %s* values'%(INP,RF))):
            if x not in seen: seen.add(x); D('bool sub_%016X(%s)'%(x,sg),x)
        at=f['pktag'] if f['packed'] else f['reptag']; at=f['argtag'] or at
        rp='(sub_%016X(%d, %d, input, &pThis->%s_))'%(f['rep'],1 if at<128 else 2,at,nm); pk='(sub_%016X(input, &pThis->%s_))'%(f['pk'],nm)
        f['do'],f['altdo']=([pk],rp) if f['packed'] else ([rp],pk); f['loop']=not f['packed']
for c in CASE: mem.append((c,4,G+'uint32 _oneof_case_;'))
byoff={}
for off,sz,t in mem: byoff.setdefault(off,[]).append((sz,t))
mem=[(off,max(z for z,_ in l),l[0][1] if len(l)==1 else 'union { %s };'%' '.join(t for _,t in l)) for off,l in byoff.items()]
C='Message_'+va; at=HB+4*nw+4; ml=[]
for off,sz,t in sorted(mem):
    if off<at: bad('members overlap at +0x%X'%off)
    al=min(sz,8)
    if (at+al-1)//al*al!=off: ml.append('    char aUnknown%03X[0x%X - 0x%X];'%(at,off,at))
    ml.append('    %s   // 0x%02X'%(t,off)); at=off+sz
L=['// A protobuf 2.6 %smessage\'s MergePartialFromCodedStream%s as protoc 2.6.1 writes it (drafted from the tags, readers'%('lite ' if lite else '',' (in its ReadMessageNoVirtual)' if wrapped else ''),'// and accessors the original uses).']
inc=['io/coded_stream.h','unknown_field_set.h','message.h','wire_format_lite.h','generated_message_util.h','repeated_field.h']
L+=['#include "google/protobuf/%s"'%h for h in inc]+(['// the varint and limit functions of coded_stream.cc are inlined at every sub-message here','#define inline __forceinline','#include "google/protobuf/io/coded_stream_ltcg.h"','#undef inline'] if opt('--force') else ['#include "google/protobuf/io/coded_stream_ltcg.h"'] if not opt('--noltcg') else [])+['#include "google/protobuf/wire_format_lite_inl.h"','#include "google/protobuf/wire_format.h"','#include <assert.h>','']
L+=(['// protobuf\'s RepeatedPtrFieldBase: the elements, how many are in use, how many exist, the array\'s size\nstruct RepeatedPtrField_14015C740\n{\n    void** ppElements;   // 0x00\n    int nSize;           // 0x08\n    int nAllocated;      // 0x0C\n    int nCapacity;       // 0x10\n};'] if RPT else [])+types+['struct %s\n{\n%s\n};'%(c,'\n'.join(m.values())) for c,m in CLS.items()]+decl+['']
if ext: L+=['struct ExtensionSet_1412A5CC0\n{\n    char aData[0x28];\n};','bool sub_0000000140AB2A90(ExtensionSet_1412A5CC0* pSet, %suint32 tag, %s, const void* pDefault, %sUnknownFieldSet* unknown_fields);   // 0x0000000140AB2A90'%(G,INP,G),dm,'']
LITE='''
// the string output stream's function table
extern const void* const g_00000001417708F0[];   // 0x00000001417708F0

typedef bool (*OutputNext_1413D2BF0)(void* pStream, void** ppData, int* pSize);
typedef void (*OutputBackUp_1413D2BF0)(void* pStream, int nCount);

struct StringOutput_1413D2BF0
{
    const void* const* pVtbl;
    void* pTarget;
};

// protobuf's CodedOutputStream, which collects the unknown fields into the message's string
struct CodedOutput_1413D2BF0
{
    StringOutput_1413D2BF0* pOutput;    // 0x00
    unsigned char* pBuffer;             // 0x08
    int nBufferSize;                    // 0x10
    int nTotalBytes;                    // 0x14
    bool bHadError;                     // 0x18
    bool bAliasing;                     // 0x19

    CodedOutput_1413D2BF0(StringOutput_1413D2BF0* pStream)
        : pOutput(pStream), pBuffer(nullptr), nBufferSize(0), nTotalBytes(0), bHadError(false), bAliasing(false)
    {
        Refresh();
        bHadError = false;
    }
    ~CodedOutput_1413D2BF0()
    {
        if (nBufferSize > 0)
            ((OutputBackUp_1413D2BF0)pOutput->pVtbl[2])(pOutput, nBufferSize);
    }
    void Refresh()
    {
        void* pData;
        OutputNext_1413D2BF0 pfNext = (OutputNext_1413D2BF0)pOutput->pVtbl[1];
        if (pfNext(pOutput, &pData, &nBufferSize))
        {
            pBuffer = (unsigned char*)pData;
            nTotalBytes += nBufferSize;
        }
        else
        {
            pBuffer = nullptr;
            nBufferSize = 0;
        }
    }
};

bool sub_0000000140A7C0B0(::google::protobuf::io::CodedInputStream* pInput, unsigned int nTag, CodedOutput_1413D2BF0* pUnknown);   // 0x0000000140A7C0B0
'''
if lite: L.append(LITE.replace('    ~CodedOutput_1413D2BF0()','    CodedOutput_1413D2BF0() {}\n    ~CodedOutput_1413D2BF0()') if opt('--lite2') else LITE)
L+=['struct %s'%C,'{','    const void* pVtbl;   // 0x00']
if lite: L+=['    void* pMetadata;   // 0x08','    char pad10[0x20];']
elif ext: L+=['    ExtensionSet_1412A5CC0 _extensions_;   // 0x08','    %sUnknownFieldSet _unknown_fields_;   // 0x30'%G]
else: L+=['    %sUnknownFieldSet _unknown_fields_;   // 0x08'%G]
L+=['    %suint32 _has_bits_[%d];   // 0x%02X'%(G,nw,HB),'    int _cached_size_;']+ml+['']+meth
if ext and default: L.append('    static %s* default_instance_;   // 0x%016X'%(C,default))
if wrapped: L.append('    __forceinline bool MergePartialFromCodedStream(%s);'%INP)
L+=['};','']
sig=('__forceinline bool %s::MergePartialFromCodedStream(%s)'%(C,INP)) if wrapped else '// 0x%016X\nbool sub_%016X(%s* pThis, %s)'%(VA,VA,C,INP)
if any(f.get('merge')==VA for f in S): sig=sig.replace('(%s* pThis'%C,'(void* pMessage'); 
L+=[sig,'{']
if any(f.get('merge')==VA for f in S): L.append('  %s* pThis = static_cast<%s*>(pMessage);'%(C,C))
if wrapped: L.append('  %s* pThis = this;'%C)
LITE2='''    CodedOutput_1413D2BF0 tUnknown;
    void* pData;
    tUnknown.pOutput = &tUnknownString;
    tUnknown.pBuffer = nullptr;
    tUnknown.nBufferSize = 0;
    tUnknown.nTotalBytes = 0;
    tUnknown.bHadError = false;
    tUnknown.bAliasing = false;
    {
        OutputNext_1413D2BF0 pfNext = (OutputNext_1413D2BF0)tUnknown.pOutput->pVtbl[1];
        if (pfNext(tUnknown.pOutput, &pData, &tUnknown.nBufferSize))
        {
            tUnknown.pBuffer = (unsigned char*)pData;
            tUnknown.nTotalBytes += tUnknown.nBufferSize;
        }
        else
        {
            tUnknown.pBuffer = nullptr;
            tUnknown.nBufferSize = 0;
        }
        tUnknown.bHadError = false;
    }'''
if lite and opt('--lite2'): L+=['  StringOutput_1413D2BF0 tUnknownString;','  tUnknownString.pVtbl = g_00000001417708F0;','  tUnknownString.pTarget = &pThis->pMetadata;',LITE2]
elif lite: L+=['  StringOutput_1413D2BF0 tUnknownString;','  tUnknownString.pVtbl = g_00000001417708F0;','  tUnknownString.pTarget = &pThis->pMetadata;','  CodedOutput_1413D2BF0 tUnknown(&tUnknownString);']
cut=next((H(o.split(',')[1]) for (_,n,o) in ins if n=='cmp' and re.match(r'eax, (0x7f|0x3fff|0x[0-9a-f]{4,})$',o)),127)
L+=['#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure','  %suint32 tag;'%G,'  for (;;) {','    ::std::pair< %suint32, bool> p = input->ReadTagWithCutoff(%d);'%(G,cut),'    tag = p.first;','    if (!p.second) goto handle_unusual;','    switch (%sGetTagFieldNumber(tag)) {'%W]
for i,f in enumerate(S):
    n=f['tag']>>3; nm=f['nm']
    L+=['      // field %d (%s)'%(n,f['kind']),'      case %d: {'%n,'        if (tag == %d) {'%f['tag']]
    if i or f.get('loop'): L.append('         parse_%s:'%nm)
    if f['kind']=='enum':
        L+=['          int value;','          DO_((%sReadPrimitive<'%W,'                   int, %sTYPE_ENUM>('%W,'                 input, &value)));','          if (%s_IsValid(value)) {'%f['E'],'            pThis->set_%s(static_cast< %s >(value));'%(nm,f['E']),'          } else {','            pThis->_unknown_fields_.AddVarint(%d, value);'%n,'          }']
    else: L+=(['          '+f['pre']] if f.get('pre') else [])+['          DO_(%s);'%d for d in f['do']]
    if f.get('has'): L.append('          pThis->set_has_%s();'%nm)
    if 'altdo' in f: L+=['        } else if (tag == %d) {'%f['alt'],'          DO_(%s);'%f['altdo']]
    L+=['        } else {','          goto handle_unusual;','        }']
    if f.get('loop'): L.append('        if (input->ExpectTag(%d)) goto parse_%s;'%(f['tag'],nm))
    L.append('        if (input->ExpectTag(%d)) goto parse_%s;'%(S[i+1]['tag'],S[i+1]['nm']) if i+1<len(S) else '        if (input->ExpectAtEnd()) goto success;')
    L+=['        break;','      }','']
L+=['      default: {','      handle_unusual:','        if (tag == 0 ||','            %sGetTagWireType(tag) =='%W,'            %sWIRETYPE_END_GROUP) {'%W,'          goto success;','        }']
if ext: L+=['        if ((%du <= tag && tag < %du)) {'%ext,'          DO_(sub_0000000140AB2A90(&pThis->_extensions_, tag, input, %s, &pThis->_unknown_fields_));'%('%s::default_instance_'%C if default else 'NULL'),'          continue;','        }']
L+=['        DO_(sub_0000000140A7C0B0(input, tag, &tUnknown));' if lite else '        DO_(%sinternal::WireFormat::SkipField(\n              input, tag, &pThis->_unknown_fields_));'%G]
L+=['        break;','      }','    }','  }','success:','  return true;','failure:','  return false;','#undef DO_','}','']
if wrapped: L+=['// 0x%016X'%VA,'bool sub_%016X(%s, %s* value)'%(VA,INP,C),'{','''  // WireFormatLite::ReadMessageNoVirtual
  %suint32 length;
  if (!input->ReadVarint32(&length)) return false;
  if (!input->IncrementRecursionDepth()) return false;
  %sio::CodedInputStream::Limit limit = input->PushLimit(length);
  if (!value->%s::MergePartialFromCodedStream(input)) return false;
  if (!input->ConsumedEntireMessage()) return false;
  input->PopLimit(limit);
  input->DecrementRecursionDepth();
  return true;'''%(G,G,C),'}','']
src='\n'.join(L)
if opt('--print'): print(src); sys.exit()
os.makedirs('work/'+va,exist_ok=True); open('work/%s/pbparse_draft.cpp'%va,'w').write(src); print('wrote draft: '+' '.join('%s:%d'%(f['kind'],f['tag']>>3) for f in S)+(' ext' if ext else '')+(' lite' if lite else '')+(' wrapped' if wrapped else ''))
if opt('--try'):
    open('work/%s/candidate.cpp'%va,'w').write(src)
    print(subprocess.run(['env','-u','TMPDIR','python3','tools/match.py','0x'+va,'--scratch'],capture_output=True,text=True).stdout)
