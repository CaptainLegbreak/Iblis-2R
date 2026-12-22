#!/usr/bin/env python3
"""protobuf_AddDesc_*: writes the source of a generated protobuf file's registration function from its disassembly.

  python contrib/families/protobuf_adddesc.py VA...      writes work/adddesc/VA.cpp and prints what match.py says

It follows the registers through the function (walk), reads off the file, the messages with their constructors, the
links between default instances and the oneof defaults (gen), and tries a few spellings of the constructor and of what
the link knew about the pointers. 139 of the image's 161 match (2r-9zy1, 2026-12-21). It does not handle the files that
register extensions (0x140818DA0, 0x14128EEF0, 0x1412BD610) or build string defaults (0x141192A20)."""
import sys,re,os,json; ROOT_=os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); sys.path.insert(0,os.path.join(ROOT_,'tools')); os.chdir(ROOT_)
import capstone; from capstone import x86; from common import *
img=Image(settings()['image']); B0=0x140000000
F={int(x[0],16):x[1] for x in json.load(open('build/functions.json'))['functions']}
REG=json.load(open('build/registry.json'))
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64); md.detail=True
FULL={}
for a,b,c,d in (('rax','eax','ax','al'),('rbx','ebx','bx','bl'),('rcx','ecx','cx','cl'),('rdx','edx','dx','dl'),('rsi','esi','si','sil'),('rdi','edi','di','dil'),('rbp','ebp','bp','bpl'),('rsp','esp','sp','spl')):
    for x in (a,b,c,d): FULL[x]=a
for i in range(8,16):
    for x in ('','d','w','b'): FULL['r%d%s'%(i,x)]='r%d'%i
def cstr(a):
    b=img.read(a-B0,400).split(b'\0')[0]; return b.decode('latin1')
class Bad(Exception): pass
def walk(va):
    I=list(md.disasm(img.read(va-B0,F[va]),va)); R={'rsp':('frame',)}; ev=[]; nobj=0; alloc=None
    def val(op,ins):
        if op.type==x86.X86_OP_IMM: return ('c',op.imm&0xffffffffffffffff if op.size==8 else op.imm&0xffffffff)
        if op.type==x86.X86_OP_REG: return R.get(FULL.get(ins.reg_name(op.reg),'?'),('u',))
    def addr(op,ins):
        m=op.mem; b=ins.reg_name(m.base) if m.base else None
        if b=='rip': return ('g',ins.address+ins.size+m.disp)
        if m.index: 
            return ('x',)
        v=R.get(FULL.get(b,b),('u',))
        if v[0] in('frame','fr'): return ('s',b,m.disp)
        if v[0]=='o': return ('o',v[1],m.disp)
        if v[0]=='gv': return ('gv',v[1],m.disp)
        if v[0]=='vt': return ('vt',v[1],m.disp)
        if v[0]=='ga': return ('g',v[1]+m.disp)
        if v[0]=='oa': return ('m',('ret',v[1]),v[2]+m.disp)
        return ('m',v,m.disp)
    for n,i in enumerate(I):
        mn=i.mnemonic; ops=i.operands
        if mn in('push','pop','nop','test','int3','ret','sub','add') and not(mn=='add' and FULL.get(i.reg_name(ops[0].reg) if ops and ops[0].type==1 else '','rsp')!='rsp'): 
            if mn=='test': ev.append(('test',val(ops[0],i),i.address))
            continue
        if mn[0]=='j': ev.append(('jmp' if mn=='jmp' else mn,ops[0].imm if ops[0].type==2 else None,i.address)); continue
        if mn=='xor' and ops[0].type==1 and ops[1].type==1 and ops[0].reg==ops[1].reg: R[FULL[i.reg_name(ops[0].reg)]]=('c',0); continue
        if mn=='lea':
            d=FULL[i.reg_name(ops[0].reg)]; m=ops[1].mem; b=i.reg_name(m.base) if m.base else None
            if b=='rip': R[d]=('ga',i.address+i.size+m.disp)
            elif not m.index and R.get(FULL.get(b,b),('u',))[0]=='c': R[d]=('c',R[FULL[b]][1]+m.disp)
            elif not m.index and R.get(FULL.get(b,b),('u',))[0]=='ret': R[d]=('oa',R[FULL[b]][1],m.disp)
            elif not m.index and R.get(FULL.get(b,b),('u',))[0]=='oa': R[d]=('oa',R[FULL[b]][1],m.disp+R[FULL[b]][2])
            else: R[d]=('fr',b,m.disp)
            continue
        if mn in('mov','movabs'):
            if ops[0].type==1:
                d=FULL.get(i.reg_name(ops[0].reg))
                if ops[1].type==3:
                    a=addr(ops[1],i)
                    if a[0]=='g': R[d]=('gv',a[1],i.address)
                    elif a[0]=='gv' and a[2]==0: R[d]=('vt',a[1])
                    elif a[0]=='o': R[d]=('of',a[1],a[2],ops[1].size)
                    else: R[d]=('mem',a)
                else: R[d]=val(ops[1],i)
            else:
                a=addr(ops[0],i); ev.append(('st',a,val(ops[1],i),ops[0].size,i.address))
            continue
        if mn=='cmp' and ops[0].type==3 and ops[0].size==8 and addr(ops[0],i)[0]=='g' and val(ops[1],i)==('c',0): ev.append(('test',('gv',addr(ops[0],i)[1],i.address),i.address)); continue
        if mn in('xorps','pxor') and ops[0].type==1 and ops[0].reg==ops[1].reg: R[i.reg_name(ops[0].reg)]=('c',0); continue
        if mn in('movups','movdqu','movaps','movdqa') and ops[0].type==3 and R.get(i.reg_name(ops[1].reg))==('c',0):
            a=addr(ops[0],i)
            if a[0]=='m':
                ev.append(('st',a,('c',0),16,i.address)); continue
        if mn=='call':
            if ops[0].type==2: t=('f',ops[0].imm)
            elif ops[0].type==3:
                a=addr(ops[0],i); t=('ind',a)
            else: t=('r',)
            ar=[R.get(x,('u',)) for x in('rcx','rdx','r8','r9')]
            ev.append(('call',t,ar,i.address))
            for x in('rcx','rdx','r8','r9','r10','r11'): R[x]=('u',)
            if t[0]=='ind' and t[1][0]=='vt' and t[1][1]==0x141F2E780 and t[1][2]==8 or t[0]=='ind' and t[1][0]=='mem' : R['rax']=('o',nobj); ev[-1]=('new',nobj,ar[1],ar[2],i.address); nobj+=1
            else: R['rax']=('ret',i.address)
            continue
        ev.append(('?',mn+' '+i.op_str,i.address))
    return I,ev

LOG=open(os.path.join(ROOT_,'contrib','families','protobuf_adddesc_log.inc')).read()
def h(a): return '%016X'%a
MODE=0
LOCAL=0
CT=1
TWO=0
def gen(va):
    I,ev=walk(va); fs='%X'%va
    GI={}; CD={}; CS={}; decl=[]; seen={}; fwd={}; types=[]; body=[]
    def fdecl(a,ret='void',ps='',cast=True):
        """name and parameter types of a callee, declared once"""
        if a in seen: return seen[a]
        e=REG['functions'].get('0x'+h(a)); own='sub_'+h(a)
        if e and e.get('proto') and e.get('text') and '::' not in e['name']:
            t=e['text']; decl.append(t.rstrip(';')+';   // 0x'+h(a)); m=re.match(r'^(.*?)\((.*)\)$',e['proto']); q=[]; d=0; cur=''
            for ch in m.group(2):
                if ch==',' and d==0: q.append(cur); cur=''; continue
                d+=ch in '(<'; d-=ch in ')>'; cur+=ch
            if cur: q.append(cur)
            for w in re.findall(r'[A-Za-z_]\w*',re.sub(r'\b\w+\(','(',t.split('(',1)[1])+' '+m.group(1)): 
                if re.search(r'\b%s\s*[*&]'%w,t) and w not in('void','char','int','unsigned','long','bool','const','float','double','short','wchar_t','__int64','struct'): fwd[w]=1
            seen[a]=(e['name'],q,m.group(1)); return seen[a]
        if e and e.get('name') and '::' in e['name']:
            c,mn=e['name'].rsplit('::',1)
            if '::' in c or '<' in c: raise Bad('method '+e['name'])
            seen[a]=(('ctor' if c==mn else 'method'),c,mn); t=e['text'].rstrip(';').replace(c+'::','',1); t=re.sub(r'\)\s*:.*$',')',t) if '::' not in t.split(')')[-1] else t; CD.setdefault(c,[]).append('    %s;   // 0x%s'%(t,h(a)))
            for w in re.findall(r'(\w+)\s*[*&]',t): 
                if w not in('void','char','int','unsigned','long','bool','const'): fwd[w]=1
            return seen[a]
        decl.append('%s %s(%s);   // 0x%s'%(ret,(e or {}).get('name') or own,ps,h(a))); seen[a]=((e or {}).get('name') or own,[x.strip() for x in ps.split(',')] if ps else [],ret); return seen[a]
    gl={}
    def gvar(a,want=None):
        if a in gl: return gl[a]
        e=REG['data'].get('0x'+h(a)) or {}; n=e.get('name') or 'g_'+h(a); p=e.get('proto') or 'void*'
        if n=='default_instance_':
            c=CLS.get('0x'+h(a),'void'); c='Message_%X'%a if c in('void','Message','MessageLite') else c
            m=re.match(r'(\w+)\s*\*$',p); ty=m.group(1) if m and (m.group(1)!='void' or e.get('proto')) else c
            if ty!='void': fwd[ty]=1
            CD.setdefault(c,[]).append('    static %s* default_instance_;   // 0x%s'%(ty,h(a))); GI[a]=(c,ty); gl[a]=(c+'::default_instance_' if LOCAL!=2 else 'Instance_%X::default_instance_'%a,ty+'*'); return gl[a]
        m=re.match(r'(?:struct |class )?(\w+)\s*\*+$',p)
        if not m: p='void*'
        elif m.group(1) not in('void','char','int','unsigned','long'): fwd[m.group(1)]=1
        decl.append('extern %s %s;   // 0x%s'%(p,n,h(a))); gl[a]=(n,p); return gl[a]
    def ga(a):
        if a in gl: return gl[a][0]
        e=REG['data'].get('0x'+h(a)) or {};
        m=re.match(r'g_0*([0-9A-F]{8,9})$',e.get('name') or '')
        if m and int(m.group(1),16)!=a:
            n='g_'+h(a); decl.append('extern const char %s[];   // 0x%s\n// iblis: differs the name the tree has for it is another address\'s'%(n,h(a))); gl[a]=(n,'char[]'); return n
        n=e.get('name') or 'g_'+h(a); p=e.get('proto') or 'char[]'
        if e.get('text') and '(' not in p and not re.search(r'struct|::',e['text']):
            m=re.match(r'extern\s+(?:const\s+)?([A-Za-z_]\w*)',e['text']); 
            if m and m.group(1) not in('void','char','int','unsigned','long','const','bool'): fwd[m.group(1)]=1
            decl.append(e['text'].rstrip(';')+';   // 0x'+h(a)); gl[a]=('' if '[' in e['text'] else '&')+n,p
        else: decl.append('extern const char %s[];   // 0x%s'%(n,h(a))); gl[a]=(n,'char[]')
        return gl[a][0]
    # head: the static, the file, the two checks
    st=next(e for e in ev if e[0]=='st' and e[1][0]=='g'); 
    if st[2][1:]!=(1,) or st[3]!=1: raise Bad('no run-once flag')
    k=next(i for i,e in enumerate(ev) if e[0]=='call' and e[1]==('f',0x140A808C0)) if any(e[0]=='call' and e[1]==('f',0x140A808C0) for e in ev) else None
    lite=k is None
    if lite: k=next(i for i,e in enumerate(ev) if e[0]=='test' and e[1][:2]==('gv',0x141F2E780))
    lea=[int(x) for x in {e[2][1] for e in ev[:k] if e[0]=='st' and e[1][0]=='s' and e[2][0]=='ga'} ]
    files=[a for a in lea if cstr(a).endswith('.cc')]; lines=[e[2][1] for e in ev[:k] if e[0]=='st' and e[1][0]=='s' and e[2][0]=='c' and e[3]==4 and 20<e[2][1]<5000]
    if len(files)!=1 or len(lines)<2: raise Bad('file %s lines %s'%(files,lines))
    # dependencies: calls between the second check and the registration
    skip={0x14005F130,0x140A6BF50,0x140BB4BD0}
    deps=[e[1][1] for e in ev[:k] if e[0]=='call' and e[1][0]=='f' and e[1][1] not in skip]
    # (a run of argument-less calls right before the registration)
    for a in deps: n=fdecl(a)[0]; body.append('    %s();'%n)
    if not lite:
        dsc=ev[k][2]; body.append('    %s(%s, %d);'%('sub_0000000140A808C0',ga(dsc[0][1]),dsc[1][1]))
        r=ev[k+2]
        if not(ev[k+1][0]=='call' and r[0]=='call' and r[1]==('f',0x140A69E20)): raise Bad('registration')
        body.append('    InternalRegisterGeneratedFile("%s", (void (*)(void*, void*))&%s);'%(cstr(r[2][1][1]),fdecl(r[2][2][1],ps='void* p1, void* p2')[0]))
    # tail
    E=[e for e in ev[k+(0 if lite else 3):]]
    # a store scheduled between a test and its jump: put it back before the test
    z=0
    while z+2<len(E):
        if E[z][0]=='test' and E[z+1][0]=='st' and any(q[0] in('je','jne') for q in E[z+2:z+5]) and all(q[0]=='st' for q in E[z+1:z+1+next(j for j,q in enumerate(E[z+1:]) if q[0]!='st')]):
            j=z+1
            while E[j][0]=='st': j+=1
            if E[j][0] in('je','jne'): E[z:j]=E[z+1:j]+[E[z]]; z=j; continue
        z+=1
    i=0; n=0; links=[]; podg=set(); LS=False
    vts={}
    def vtab(a):
        n0=ga(a); vts[a]=vts.get(a,0)+1
        if vts[a]==1: return n0
        n2='%s_%d'%(n0,vts[a]); decl.append('extern const char %s[];   // 0x%s\n// iblis: differs a second class whose table the link folded into the same one'%(n2,h(a))); return n2
    def isobj(v,o): return v==('ret',o)
    while i<len(E):
        e=E[i]
        if e[0]=='test' and e[1][:2]==('gv',0x141F2E780):
            if E[i+1][0]!='jne' or E[i+2][:2]!=('st',('g',0x141F2E6B8)) or E[i+3][:2]!=('st',('g',0x141F2E780)): raise Bad('allocator')
            c=E[i+4]
            if c[0]!='call' or c[1][0]!='ind' or c[1][1][2]!=8: raise Bad('allocate')
            size=c[2][1][1]; al=c[2][2][1]; o=c[3]; i+=5
            if E[i][:2]!=('test',('ret',o)) or E[i+1][0]!='je': raise Bad('new')
            i+=2; stm=[]; fields={}; late=False; pair=0; lit=set()
            for z in E[i:]:
                if z[0]=='jmp': break
                if z[0]=='st' and z[1][0]=='m' and z[1][1]==('ret',o) and z[2]==('c',0x800000000000000f): lit.add(z[1][2])
            n+=1; T='Object%d_%s'%(n,fs)
            while E[i][0]!='jmp':
                x=E[i]
                if x[0]=='st' and x[1][0]=='g' and stm==[('ctor',)] or x[0]=='st' and x[1][0]=='g' and len(stm)==1 and stm[0][0]=='call' and x[2][0]=='ret' and x[2][1]==E[i-1][3]: E.insert(i,('jmp',0,0)); continue
                if x[0]=='st' and x[1][0]=='g' and x[2]==('ret',o) and x[3]==8 and E[i+1][0]=='jmp':
                    j=i+2
                    if not(E[j][:3]==('st',x[1],('c',0)) and E[j+1][0]=='call' and E[j+1][1][0]=='f' and E[j+2][0]=='st' and E[j+2][2][:2]==('gv',x[1][1])): raise Bad('merged tail')
                    # as if written apart: the store, then the link with its test
                    E[i+1:j+1]=[('jmp',0,0),('st',x[1],('c',0),8,0),('test',('gv',x[1][1],0),0),('jne',0,0)]; del E[i]; continue
                if x[0]=='st' and x[1][0]=='m' and x[1][1]==('ret',o):
                    off,w=x[1][2],x[3]; v=x[2]
                    if v==('c',0x800000000000000f): lit.add(off)
                    if off==0 and v[0]=='ga': stm.insert(0,('vt',vtab(v[1]))); fields[0]=('const void*','pVtbl')
                    elif MODE!=1 and w==8 and v==('c',0) and off%8==0 and not pair and (off==16 and 24 not in lit or off==0x30 and 24 in lit or stm and stm[-1]==('call','sub_0000000140713320()')) :
                        pair=off; fields[off+4]=('int','nCachedSize'); stm.append(('f',off+4,'0'))
                        if MODE==0: stm.append(('mem',off,4))
                        else: late=True
                    elif w==4 and v==('c',0) and off==(0x30 if 24 in lit else 16) and not pair: pair=off; stm.append(('mem',off,4))
                    elif off==20 and w==8 and v==('c',0):
                        fields[20]=('int','nCachedSize'); fields[24]=('int','n18'); stm+=[('f',20,'0'),('f',24,'0')]
                    elif w==16: stm.append(('mem',off,16))
                    elif off%w:
                        if v!=('c',0) or off%4: raise Bad('odd store')
                        for q in range(0,w,4): fields[off+q]=('int','n%02X'%(off+q)); stm.append(('f',off+q,'0'))
                    else:
                        ty={8:'void*',4:'int',2:'short',1:'bool'}[w]
                        if v[0]=='c': s=str(v[1]) if w<8 else ('nullptr' if v[1]==0 else '(void*)0x%Xull'%v[1])
                        elif v[0]=='gv' and v[1]==0x141DEAF58:
                            gt=gvar(v[1])
                            if not any(q[0]=='empty' for q in stm):
                                at=max([q for q,z in enumerate(stm) if z[0]=='call'],default=len(stm)-1)+1; stm.insert(at,('empty','%s pEmpty = %s'%(gt[1],gt[0])))
                            s='(void*)pEmpty'
                        elif v[0]=='gv': s='(void*)'+gvar(v[1])[0]
                        elif v[0]=='ga': s='(void*)'+ga(v[1])
                        elif v[0]=='oa' and v[1]==o: s='(char*)this + 0x%X'%v[2]
                        else: raise Bad('store %s'%(v,))
                        if fields.get(off,(ty,))[0]!=ty: raise Bad('two widths')
                        fields[off]=(ty,'n%02X'%off if w<8 else 'p%02X'%off); stm.append(('f',off,s))
                elif x[0]=='call' and x[1][0]=='f':
                    f=x[1][1]
                    if x[2][0]==('ret',o): 
                        q=fdecl(f,ps='void* pThis')
                        if q[0]=='ctor':
                            if stm or E[i+1][0]!='jmp' and E[i+1][:2][-1][0]!='g': raise Bad('base ctor')
                            T=q[1]; CS[T]=(size,al); stm.append(('ctor',))
                        elif q[0]=='method': stm.append(('call','((%s*)this)->%s()'%(q[1],q[2])))
                        elif not stm and (E[i+1][0]=='st' and E[i+1][1][0]=='g' and E[i+1][2]==('ret',x[3]) or CT and E[i+1][0]=='jmp'):
                            # a real constructor: the caller keeps the pointer it returns
                            T='Constructed_%X'%f; CS[T]=(size,al); stm.append(('ctor',)); e0=REG['functions'].get('0x'+h(f))
                            if T not in CD: CD[T]=['    %s();   // 0x%s'%(T,h(f))]+(['    // iblis: differs a constructor: the caller uses the object it returns'] if e0 else [])
                            decl[:]=[z for z in decl if not z.endswith('// 0x'+h(f))]
                        else: stm.append(('call','%s((%s)this)'%(q[0],q[1][0] if q[1] else 'void*')))
                    elif x[2][0][0]=='oa' or x[2][0][0]=='u' or x[2][0][0] in('gv','ga','c'):
                        nm,ps,rt=fdecl(f); stm.append(('call',nm+'()'))
                    else: raise Bad('ctor call %s'%(x[2],))
                elif x[0]=='test' and E[i+1][0] in('je','jne'): raise Bad('ctor branch')
                else: raise Bad('ctor %s'%(x,))
                i+=1
            i+=1
            if late: stm.append(('mem',pair,4))
            g=E[i]
            if g[0]!='st' or g[1][0]!='g' or g[3]!=8: raise Bad('no global after new: %s'%(g,))
            i+=1; nm,ty=gvar(g[1][1]); lastg=g[1][1]
            for so in sorted(lit):       # an inline string member: data, size, capacity, 16-byte buffer
                b0=so-16; own=[b0,b0+8,b0+16,b0+24]
                if all(q in fields for q in own):
                    first=min(z for z,x in enumerate(stm) if x[0]=='f' and x[1] in own)
                    stm=[x for z,x in enumerate(stm) if not(x[0]=='f' and x[1] in own) or z==first]; stm[first]=('str',b0)
                    for q in own: del fields[q]
                    fields[b0]=('LiteString_%s'%fs,'tText%02X'%b0); LS=True
            ctor=len(stm)==1 and stm[0][0]=='call'
            L=['struct %s'%T,'{']; at=0
            if ctor: L.append('    char aData[0x%X];'%size)
            else:
                ms=sorted([(o2,f) for o2,f in fields.items()]); occ=sorted([(o2,{'LiteString_%s'%fs:40,'void*':8,'const void*':8,'int':4,'unsigned':4,'short':2,'bool':1}[f[0]],f) for o2,f in ms]+[(x[1],x[2],('unsigned','aHasBits[1]') if x[2]==4 else ('char','a%02X[%d]'%(x[1],x[2]))) for x in stm if x[0]=='mem'],key=lambda q:q[0])
                for o2,w,f in occ:
                    if o2<at: raise Bad('overlap')
                    if o2>at: L.append('    char pad%02X[0x%X];'%(at,o2-at))
                    L.append('    %s %s;'%f); at=o2+w
                if size>at: L.append('    char pad%02X[0x%X];'%(at,size-at))
            pod=stm and all(x[0]=='f' and x[2] in('0','nullptr') or x[0]=='mem' for x in stm)
            inits=['pVtbl(%s)'%x[1] for x in stm if x[0]=='vt']
            if any(x[0]=='str' for x in stm): L.append('    %s()\n        : %s\n    {'%(T,', '.join(inits))); stm=[x for x in stm if x[0]!='vt']
            else: L.append('    %s()\n    {'%T)
            for x in stm if stm!=[('ctor',)] else []: L.append('        '+{'vt':lambda:'pVtbl = %s;'%x[1],'str':lambda:'','mem':lambda:'memset(aHasBits, 0, sizeof(aHasBits));' if x[2]==4 else 'memset(a%02X, 0, sizeof(a%02X));'%(x[1],x[1]),'f':lambda:'%s = %s;'%(fields[x[1]][1],x[2]),'call':lambda:x[1]+';','empty':lambda:x[1]+';'}[x[0]]())
            L+=['    }','    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x%X); }'%al,'};']
            if stm==[('ctor',)]: L=[]
            if L: types.append('\n'.join(L))
            if pod:
                podg.add(lastg)
                i0=next(q for q,z in enumerate(L) if z.startswith('    %s()'%T)); i1=next(q for q,z in enumerate(L) if 'static void* operator new' in z); del L[i0:i1]; types[-1]='\n'.join(L)
            body.append('    %s = (%s)new %s%s;'%(nm,ty,T,'()' if pod else '')); continue
        if e[0]=='test' and e[1][0]=='gv' and E[i+1][0]=='jne' and E[i+2][0]=='call' and E[i+3][0]=='st' and (E[i+3][1][0]=='gv' or E[i+3][1][0]=='m' and E[i+3][1][1]==('c',0)):
            y=e[1][1]; f=E[i+2][1][1]; s=E[i+3]; x=s[1][1] if s[1][0]=='gv' else lastg
            if s[2][:2]!=('gv',y): raise Bad('default instance link')
            fn='protobuf_AddDesc_'+fs if f==va else fdecl(f)[0]
            yn=gvar(y); xn=gvar(x); 
            if x in podg:       # a oneof's shared default, set from the owner's InitAsDefaultInstance
                z='if (%s == nullptr)\n            %s();\n        *(void**)((char*)%s + 0x%X) = (void*)%s;'%(yn[0],fn,xn[0],s[1][2],yn[0])
                if links and body[-1]==('link',len(links)-1): links[-1][2].append((z,None,None))
                else: body.append('    '+z)
                i+=4; continue
            if links and links[-1][0]==x: links[-1][2].append((s[1][2],yn[0],fn))
            else: links.append((x,xn[0],[(s[1][2],yn[0],fn)])); body.append(('link',len(links)-1))
            i+=4; continue
        if e[0]=='st' and e[1][0]=='gv' and e[2][0]=='gv' and links and e[3]==8 and any(z[1] and z[1]==gvar(e[2][1])[0] for l in links for z in l[2]):
            yn=gvar(e[2][1])[0]; fn=[z[2] for l in links for z in l[2] if z[1]==yn][-1]; x=e[1][1]     # the test folded: the pointer is known by now
            if x in podg: links[-1][2].append(('*(void**)((char*)%s + 0x%X) = (void*)%s;'%(gvar(x)[0],e[1][2],yn),None,None))
            elif links[-1][0]==x: links[-1][2].append((e[1][2],yn,fn))
            else: links.append((x,gvar(x)[0],[(e[1][2],yn,fn)])); body.append(('link',len(links)-1))
            i+=1; continue
        if e[0]=='st' and e[1][0]=='gv' and e[2][:2]==('gv',0x141DEAF58) and e[3]==8:
            x=e[1][1]; z=(e[1][2],gvar(0x141DEAF58)[0],None)
            if links and links[-1][0]==x: links[-1][2].append(z)
            else: links.append((x,gvar(x)[0],[z])); body.append(('link',len(links)-1))
            i+=1; continue
        if e[0]=='st' and e[1][0]=='gv' and (e[2][0] in('c','ga')):
            x=e[1][1]; T={8:'void*',4:'int',2:'short',1:'bool'}.get(e[3])
            if not T: raise Bad('oneof width')
            v=('nullptr' if e[2]==('c',0) else '(void*)0x%Xull'%e[2][1] if e[2][0]=='c' else '(void*)'+ga(e[2][1])) if T=='void*' else str(e[2][1])
            z='*(%s*)((char*)%s + 0x%X) = %s;'%(T,gvar(x)[0],e[1][2],v)
            if links and body and body[-1]==('link',len(links)-1): links[-1][2].append((z,None,None))
            else: body.append('    '+z)
            i+=1; continue
        if e[0]=='call' and e[1]==('f',0x140A6C280):
            nm=fdecl(0x140A6C280,ps='void (*pfnShutdown)()')[0]; body.append('    %s(&%s);'%(nm,fdecl(e[2][0][1])[0])); i+=1; break
        if e[0]=='call' and e[1][0]=='f' and e[2][0][0]=='gv':
            q=fdecl(e[1][1],ps='void* pThis'); g=gvar(e[2][0][1])
            body.append('    ((%s*)%s)->%s();'%(q[1],g[0],q[2]) if q[0]=='method' else '    %s((%s)%s);'%(q[0],q[1][0] if q[1] else 'void*',g[0])); i+=1; continue
        raise Bad('tail %s'%(e,))
    rest=[e for e in E[i:] if not(e[0]=='?' and 'xor rcx' in e[1]) and not(e[0]=='call' and e[1][1] in(0x14156DEB0,0x14157AA18))]
    if rest: raise Bad('rest %s'%(rest[:2],))
    for q,l in enumerate(links):
        types.append('// Points the default instance at the default instances of its message fields.\nstruct Links%d_%s\n{\n    __forceinline void InitAsDefaultInstance()\n    {\n%s\n    }\n};'%(q+1,fs,'\n'.join('        '+z[0] if z[1] is None else '        *(void**)((char*)this + 0x%X) = (void*)%s;'%z[:2] if z[2] is None else ('        if (%s == nullptr)\n            %s();\n        *(void**)((char*)this + 0x%X) = (void*)%s;'%(z[1],z[2],z[0],z[1]) if LOCAL else '        *(void**)((char*)this + 0x%X) = DefaultInstance((void*&)%s, &%s);'%z) for z in l[2])))
    if any(z[2]=='protobuf_AddDesc_'+fs for l in links for z in l[2]): decl.append('void protobuf_AddDesc_%s();   // 0x%s'%(fs,h(va)))
    body=['    ((Links%d_%s*)%s)->InitAsDefaultInstance();'%(z[1]+1,fs,links[z[1]][1]) if isinstance(z,tuple) else z for z in body]
    if LS: types.insert(0,'// A string with a 16-byte inline buffer.\nstruct LiteString_%s\n{\n    char* pData;\n    unsigned long long nSize;\n    unsigned long long nCapacity;\n    char aBuffer[16];\n\n    LiteString_%s()\n        : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full)\n    {\n        *pData = 0;\n    }\n};'%(fs,fs))
    if LOCAL==3: ys={'g_0000000141DEAF58'}
    elif LOCAL==2:
        ys={n for a,(n,t) in gl.items() if t.endswith('*') and '::' not in n}
    elif LOCAL:
        ys={z[1] for l in links for z in l[2] if z[1] and '::' not in z[1] and z[2]}
    if LOCAL:
        first=True
        for q,l in enumerate(decl):
            m=re.match(r'extern (.*\*) (g_\w+);   (// 0x\w+)$',l)
            if m and m.group(2) in ys:
                decl[q]=('// file-local here: the link knew that nobody takes the address of a default instance pointer\n' if first else '')+'static %s %s;   %s'%m.groups(); first=False
    f=cstr(files[0]).replace('\\','\\\\')
    src='// The generated registration of one protobuf file: checks that the library is starting up, '+('registers the encoded\n// file and its messages, ' if not lite else '\n// ')+'builds the default instances and links them. Written by a generator from the disassembly.\n#include "D2R/Allocator.h"\n#include <cstring>\n\n'+LOG+'\n'.join('struct %s;'%w for w in dict.fromkeys(list(fwd)+list(CD)))+'\n'+'\n'.join('struct %s\n{\n%s\n%s};'%(c,'\n'.join(v),'    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x%X); }\n    char aData[0x%X];\n'%(CS[c][1],CS[c][0]) if c in CS else '') for c,v in CD.items())+'\n'+'\n'.join(decl)+('' if lite else '''

void sub_0000000140A808C0(const void* pEncoded, int nSize);   // 0x0000000140A808C0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void sub_0000000140A69E20(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x0000000140A69E20
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_0000000140A69D80();
    sub_0000000140A69E20(pFactory, szFile, pfnRegister);
}
''')+'\n\n'+('// X::default_instance(): builds the file first when it has not run yet.\ninline void* DefaultInstance(void*& pInstance, void (*pfnAddDesc)())\n{\n    if (pInstance == nullptr)\n        pfnAddDesc();\n    return pInstance;\n}\n\n' if links and not LOCAL else '')+'\n\n'.join(types)
    src+='\n\n// 0x%s\nvoid protobuf_AddDesc_%s()\n{\n    static bool already_here = false;\n    if (already_here)\n        return;\n    already_here = true;\n\n#line %d "%s"\n    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());\n#line %d\n    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());\n%s\n}\n'%(h(va),fs,lines[0],f,lines[1],'\n'.join(body))
    if LOCAL==2:
        for a,(c,ty) in GI.items():
            src=re.sub(r'^    static %s\* default_instance_;   // 0x%s\n'%(ty,h(a)),'',src,flags=re.M)
            k=src.index('\n\n',src.index('inline bool IsStartupProtobufLibraryComplete'))
            src=src[:k]+'\n// %s::default_instance_, file-local here: the link knew that nobody takes its address\n%snamespace Instance_%X\n{\nstatic %s* default_instance_;   // 0x%s\n}'%(c,'' if ty=='void' else 'struct %s;\n'%ty,a,ty,h(a))+src[k:]
        src=re.sub(r'^struct \w+\n\{\n\n?\};\n','',src,flags=re.M)
    return src
CLS={}
def classes():
    import subprocess
    for l in subprocess.run("grep -hE 'static +\\w+ *\\* *default_instance_;' queue/matched/*/candidate.cpp",shell=True,capture_output=True,text=True).stdout.split('\n'):
        m=re.match(r'\s*static\s+(\w+)\s*\*\s*default_instance_;\s*// (0x\w+)',l)
        if m: CLS.setdefault(m.group(2),m.group(1))
if __name__=='__main__':
    import family,collections; os.makedirs('work/adddesc',exist_ok=True); classes(); C=collections.Counter()
    for a in sys.argv[1:]:
        best=None
        for LOCAL,MODE,CT in ((2,0,1),(2,0,0),(2,2,1),(0,0,1),(3,0,1),(0,0,0),(1,0,1),(1,0,0),(2,1,1),(0,1,1)):
            if LOCAL==1 and best and best[0]!='skip' and 'InitAsDefaultInstance' not in best[4]: continue
            try: s=gen(int(a,16))
            except Exception as e: best=best or ('skip',type(e).__name__+' '+str(e)[:140],'',9999); break
            st,t,more=family.judge('%016X'%int(a,16),s)
            m=' | '.join(more); d=re.search(r'(\d+) byte\(s\) differ',m); z=min(re.finditer(r'ours is (\d+) bytes, the original is (\d+)',m),key=lambda y:abs(int(y.group(1))-int(y.group(2))),default=None)
            q=0 if st=='EQUAL' else 1 if st=='INCONSISTENT' else 500+abs(int(z.group(1))-int(z.group(2))) if z else 2+int(d.group(1)) if d else 5000
            if best is None or q<best[3]: best=(st,m,t,q,s,LOCAL,MODE)
            if st=='EQUAL': break
        C[best[0]]+=1
        if best[2]: open('work/adddesc/%s.cpp'%a,'w').write(best[2])
        print(a,F[int(a,16)],best[0],'mode %s%s'%(best[5],best[6]) if len(best)>5 else '','' if best[0]=='EQUAL' else re.sub(r'with the run-once.*?has it: ','',best[1])[:200],flush=True)
    print(dict(C))
