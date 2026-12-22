#!/usr/bin/env python3
"""The .proto files the game was built from, written back out of the image.

  proto_sources.py            write Source/Proto/**.proto and compile each back with protoc to check it
  proto_sources.py --check    check only

Generated protobuf code registers its file as an encoded FileDescriptorProto (InternalAddGeneratedFile, 0x140A808C0).
That descriptor is the .proto file but for comments and layout, so the text here is Blizzard's: file, package, message,
field, enum and service names, numbers, types, defaults and options. 131 files compile back to the image's descriptor
(json names aside, which newer protoc adds; the pieces of one message option merged, as newer protoc writes them; and
one allow_alias newer protoc refuses). The 132nd, google/protobuf/descriptor.proto, is the library's own. The 30 lite
files (bgs-sdk telemetry) have no descriptor in the image: only their classes' full names are known (GetTypeName).

build/proto_names.json ties the names to addresses: AddDesc makes a file's default instances in the order the file
declares its messages (the counts agree in all 132 files), each object's constructor stores its vtable, and the
vtable's slots are MessageLite's and Message's virtuals. Needs: pip install protobuf grpcio-tools."""
import sys,os,json,struct,re; ROOT_ = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); sys.path.insert(0, os.path.join(ROOT_, 'tools')); os.chdir(ROOT_); import common,capstone
from google.protobuf import descriptor_pb2 as D
img=common.Image(common.settings()['image']); B=0x140000000
F=json.load(open('build/functions.json'))['functions']; md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64)
out=[]
for x in F:
    v,s=int(x[0],16),x[1]
    if s<100 or s>20000: continue
    b=img.read(v-B,s); i=b.find(b'\xe8')
    while i>=0 and i+5<=len(b):
        if v+i+5+struct.unpack_from('<i',b,i+1)[0]==0x140A808C0:
            I=list(md.disasm(b[max(0,i-64):i],0)) if 0 else list(md.disasm(b,v)); k=next(j for j,q in enumerate(I) if q.address==v+i); p=n=None
            for q in reversed(I[max(0,k-8):k]):
                if p is None and q.mnemonic=='lea' and q.op_str.startswith('rcx, [rip'): m=re.search(r'rip ([+-]) (0x\w+|\d+)',q.op_str); p=q.address+q.size+int(m.group(1)+str(int(m.group(2),0)))
                if n is None and q.mnemonic=='mov' and q.op_str.startswith('edx, 0x'): n=int(q.op_str.split(', ')[1],16)
            try: f=D.FileDescriptorProto.FromString(img.read(p-B,n)); out.append(dict(adddesc='%X'%v,data='%X'%p,size=n,raw=img.read(p-B,n).hex(),name=f.name,package=f.package,messages=[m.name for m in f.message_type],enums=[e.name for e in f.enum_type],services=[q.name for q in f.service],syntax=f.syntax))
            except Exception as e: print('%X'%v,p and hex(p),n,repr(e)[:80])
            break
        i=b.find(b'\xe8',i+1)
import sys,os,json,subprocess,shutil
from google.protobuf import descriptor_pb2 as D, text_format
F=D.FieldDescriptorProto; TN={v:k[5:].lower() for k,v in F.Type.items()}; LB={1:'optional',2:'required',3:'repeated'}
OUT='Source/Proto'
def lit(s): 
    r=''
    for c in (s.encode('utf-8') if isinstance(s,str) else s): r+=chr(c) if 32<=c<127 and c not in(34,92) else '\\%03o'%c
    return '"%s"'%r
def unknown(o): return o.SerializeToString()
class P:
    def __init__(s,f,pool): s.f=f; s.L=[]; s.pool=pool; s.ext=pool['ext']
    def w(s,i,t): s.L.append('  '*i+t if t else '')
    def opts(s,o,kind):
        """known options by name, extensions by the names the files declare"""
        r=[]
        for d,v in o.ListFields():
            if d.is_extension: continue
            if d.name=='uninterpreted_option': continue
            if d.type==d.TYPE_ENUM: v=d.enum_type.values_by_number[v].name
            elif d.type==d.TYPE_BOOL: v='true' if v else 'false'
            elif d.type==d.TYPE_STRING: v=lit(v)
            elif d.type==d.TYPE_MESSAGE: continue
            r.append((d.name,str(v)))
        raw=s.unk(o)
        cnt={}
        for num,wt,val in raw: cnt[num]=cnt.get(num,0)+1
        for num,wt,val in raw:
            e=s.ext.get((kind,num))
            if not e: r.append(('/*unknown %d*/'%num,'0')); continue
            if e[1].type==11 and (cnt[num]>1 and e[1].label!=3 or len(s.wire(val))==1 and e[1].label!=3): r+=s.pieces('(%s)'%e[0],e[1].type_name,val)
            else: r+=s.exval(e,wt,val)
        return r
    def pieces(s,n,tn,b):
        r=[]; by={f.number:f for f in s.pool['msg'][tn].field}
        for k,w,v in s.wire(b):
            f=by[k]; r+=s.pieces(n+'.'+f.name,f.type_name,v) if f.type==11 and f.label!=3 else [(n+'.'+f.name,'{ %s }'%s.msgtext(f.type_name,v) if f.type==11 else s.scalar(f,w,v))]
        return r
    def unk(s,o):
        o2=type(o)(); o2.CopyFrom(o); 
        for d,_ in o.ListFields():
            if not d.is_extension: o2.ClearField(d.name)
        return s.wire(o2.SerializeToString())
    def wire(s,b):
        r=[]; i=0
        def vi():
            nonlocal i; x=sh=0
            while True:
                c=b[i]; i+=1; x|=(c&127)<<sh; sh+=7
                if c<128: return x
        while i<len(b):
            t=vi(); n,w=t>>3,t&7
            if w==0: r.append((n,0,vi()))
            elif w==2: l=vi(); r.append((n,2,b[i:i+l])); i+=l
            elif w==5: r.append((n,5,b[i:i+4])); i+=4
            elif w==1: r.append((n,1,b[i:i+8])); i+=8
        return r
    def scalar(s,fd,wt,v):
        import struct
        t=fd.type
        if t==8: return 'true' if v else 'false'
        if t==14: return s.pool['enum'][fd.type_name].get(v if v<1<<63 else v-(1<<64),str(v))
        if t in(9,12): return lit(v)
        if t==1: return repr(struct.unpack('<d',v)[0])
        if t==2: return repr(struct.unpack('<f',v)[0])
        if t in(17,18): return str((v>>1)^-(v&1))
        if t in(6,16): return str(int.from_bytes(v,'little',signed=t==16))
        if t in(7,15): return str(int.from_bytes(v,'little',signed=t==15))
        if t in(3,5) and v>=1<<63: v-=1<<64
        return str(v)
    def msgtext(s,tn,b):
        m=s.pool['msg'][tn]; by={f.number:f for f in m.field}; r=[]
        for n,w,v in s.wire(b):
            f=by[n]
            if f.type==11: r.append('%s { %s }'%(f.name,s.msgtext(f.type_name,v)))
            elif w==2 and f.type not in(9,12):
                i=0
                q=P(s.f,s.pool); 
                vals=[]; 
                j=0; x=sh=0
                for c in v:
                    x|=(c&127)<<sh; sh+=7
                    if c<128: vals.append(x); x=sh=0
                r+=['%s: %s'%(f.name,s.scalar(f,0,z)) for z in vals]
            else: r.append('%s: %s'%(f.name,s.scalar(f,w,v)))
        return ' '.join(r)
    def exval(s,e,wt,v):
        full,fd=e; n='(%s)'%full
        if fd.type==11: return [(n,'{ %s }'%s.msgtext(fd.type_name,v))]
        return [(n,s.scalar(fd,wt,v))]
    def br(s,o,kind,extra=()):
        r=list(extra)+['%s = %s'%q for q in s.opts(o,kind)]; return ' [%s]'%', '.join(r) if r else ''
    def ty(s,f): 
        if f.type in(11,14): return f.type_name
        return TN[f.type]
    def field(s,i,f,one=False):
        ex=[]
        if f.HasField('default_value'):
            d=f.default_value; ex.append('default = '+(lit(d) if f.type==9 else '"%s"'%d if f.type==12 else d))
        s.w(i,'%s%s %s = %d%s;'%('' if one or s.f.syntax=='proto3' and f.label==1 else LB[f.label]+' ',s.ty(f),f.name,f.number,s.br(f.options,'FieldOptions',ex)))
    def enum(s,i,e):
        s.w(i,'enum %s {'%e.name)
        for k,v in s.opts(e.options,'EnumOptions'): s.w(i+1,'option %s = %s;'%(k,v))
        for v in e.value: s.w(i+1,'%s = %d%s;'%(v.name,v.number,s.br(v.options,'EnumValueOptions')))
        s.w(i,'}')
    def exts(s,i,L):
        by=[]
        for f in L:
            if not by or by[-1][0]!=f.extendee: by.append((f.extendee,[]))
            by[-1][1].append(f)
        for x,fs in by:
            s.w(i,'extend %s {'%x)
            for f in fs: s.field(i+1,f)
            s.w(i,'}'); s.w(0,'')
    def msg(s,i,m):
        s.w(i,'message %s {'%m.name)
        for k,v in s.opts(m.options,'MessageOptions'): s.w(i+1,'option %s = %s;'%(k,v))
        for q in m.nested_type: s.msg(i+1,q); s.w(0,'')
        for e in m.enum_type: s.enum(i+1,e); s.w(0,'')
        done=set()
        for f in m.field:
            if f.HasField('oneof_index'):
                if f.oneof_index in done: continue
                done.add(f.oneof_index); s.w(i+1,'oneof %s {'%m.oneof_decl[f.oneof_index].name)
                for g in m.field:
                    if g.HasField('oneof_index') and g.oneof_index==f.oneof_index: s.field(i+2,g,True)
                s.w(i+1,'}')
            else: s.field(i+1,f)
        for r in m.extension_range: s.w(i+1,'extensions %d to %s;'%(r.start,'max' if r.end>=536870912 else r.end-1))
        s.exts(i+1,m.extension); s.w(i,'}')
    def file(s):
        f=s.f; s.w(0,'syntax = "%s";'%(f.syntax or 'proto2')); s.w(0,'')
        if f.package: s.w(0,'package %s;'%f.package); s.w(0,'')
        for k,d in enumerate(f.dependency): s.w(0,'import %s"%s";'%('public ' if k in f.public_dependency else 'weak ' if k in f.weak_dependency else '',d))
        if f.dependency: s.w(0,'')
        o=s.opts(f.options,'FileOptions')
        for k,v in o: s.w(0,'option %s = %s;'%(k,v))
        if o: s.w(0,'')
        s.exts(0,f.extension)
        for e in f.enum_type: s.enum(0,e); s.w(0,'')
        for m in f.message_type: s.msg(0,m); s.w(0,'')
        for v in f.service:
            s.w(0,'service %s {'%v.name)
            for k,x in s.opts(v.options,'ServiceOptions'): s.w(1,'option %s = %s;'%(k,x))
            for r in v.method:
                q=s.opts(r.options,'MethodOptions'); h='rpc %s(%s%s) returns (%s%s)'%(r.name,'stream ' if r.client_streaming else '',r.input_type,'stream ' if r.server_streaming else '',r.output_type)
                if q: s.w(1,h+' {'); [s.w(2,'option %s = %s;'%z) for z in q]; s.w(1,'}')
                else: s.w(1,h+';')
            s.w(0,'}'); s.w(0,'')
        return '\n'.join(s.L).rstrip()+'\n'
if __name__=='__main__':
    fs=[(o,D.FileDescriptorProto.FromString(bytes.fromhex(o['raw']))) for o in out]
    pool=dict(ext={},msg={},enum={})
    def reg(m,p):
        n=p+'.'+m.name; pool['msg'][n]=m
        for e in m.enum_type: pool['enum'][n+'.'+e.name]={v.number:v.name for v in e.value}
        for x in m.extension: pool['ext'][(x.extendee.split('.')[-1],x.number)]=((n+'.'+x.name)[1:],x)
        for q in m.nested_type: reg(q,n)
    for o,f in fs:
        p='.'+f.package if f.package else ''
        for m in f.message_type: reg(m,p)
        for e in f.enum_type: pool['enum'][p+'.'+e.name]={v.number:v.name for v in e.value}
        for x in f.extension: pool['ext'][(x.extendee.split('.')[-1],x.number)]=((p+'.'+x.name)[1:],x)
    if '--check' not in sys.argv: shutil.rmtree(OUT,ignore_errors=True)
    for o,f in ([] if '--check' in sys.argv else fs):
        if f.name.startswith('google/protobuf/descriptor'): continue
        q=OUT+'/'+f.name; os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'w').write(P(f,pool).file())
    CK='/tmp/protock'; shutil.rmtree(CK,ignore_errors=True); shutil.copytree(OUT,CK); alias=set()
    for r0,_,fn in os.walk(CK):
        for z in fn:
            t=open(r0+'/'+z).read(); import re; t2=t
            for m in re.finditer(r'enum \w+ \{\n(?:.*\n)*?\s*\}\n',t):
                nums=re.findall(r'= (-?\d+)[ ;]',m.group(0))
                if 'allow_alias = true' in m.group(0) and len(nums)==len(set(nums)): t2=t2.replace(m.group(0),re.sub(r'.*allow_alias.*\n','',m.group(0))); alias.add(z)
            open(r0+'/'+z,'w').write(t2)
    import grpc_tools; inc=os.path.dirname(grpc_tools.__file__)+'/_proto'; ok=0; bad=[]
    for o,f in fs:
        if f.name.startswith('google/protobuf/descriptor'): print('library file',f.name); continue
        r=subprocess.run([sys.executable,'-m','grpc_tools.protoc','-I'+CK,'-I'+inc,'--descriptor_set_out=/tmp/ds.pb',CK+'/'+f.name],capture_output=True,text=True)
        if r.returncode: bad.append((f.name,r.stderr.strip()[-200:])); continue
        g=[x for x in D.FileDescriptorSet.FromString(open('/tmp/ds.pb','rb').read()).file if x.name==f.name][0]
        def enc(n):
            r=b''
            while True:
                r+=bytes([(n&127)|(128 if n>127 else 0)]); n>>=7
                if not n: return r
        def merge(opt):       # the pieces of one message option as one entry, as a newer protoc writes them
            W=P(f,pool).wire(opt.SerializeToString(deterministic=True)); kind=type(opt).DESCRIPTOR.name; G=[]; at={}
            for n,w,v in W:
                e=pool['ext'].get((kind,n))
                if w==2 and e and e[1].type==11 and e[1].label!=3 and n in at: G[at[n]][2]+=v; continue
                at[n]=len(G); G.append([n,w,v])
            put=lambda L: b''.join(enc(n<<3|w)+(enc(v) if w==0 else enc(len(v))+v if w==2 else v) for n,w,v in sorted(L,key=lambda q:q[0]))
            for q in G:
                e=pool['ext'].get((kind,q[0]))
                if q[1]==2 and e and e[1].type==11: q[2]=put(P(f,pool).wire(q[2]))
            b=b''.join(enc(n<<3|w)+(enc(v) if w==0 else enc(len(v))+v if w==2 else v) for n,w,v in sorted(G,key=lambda q:q[0])); opt.ParseFromString(b)
        def walkopt(z):
            for d,v in z.ListFields():
                if d.type!=d.TYPE_MESSAGE: continue
                for q in (v if d.is_repeated else [v]):
                    if q.DESCRIPTOR.name.endswith('Options'): merge(q)
                    else: walkopt(q)
        def strip(x):
            y=D.FileDescriptorProto(); y.CopyFrom(x); walkopt(y)
            if y.syntax=='proto2': y.ClearField('syntax')
            def m(z):
                for q in z.field: q.ClearField('json_name')
                for q in z.extension: q.ClearField('json_name')
                for q in z.nested_type: m(q)
            def al(es):
                for e in es:
                    if e.options.allow_alias and len({v.number for v in e.value})==len(e.value):
                        e.options.ClearField('allow_alias')
                        if not e.options.ByteSize(): e.ClearField('options')
            def al2(z):
                al(z.enum_type); [al2(q) for q in z.nested_type]
            al(y.enum_type); [al2(z) for z in y.message_type]
            for z in y.message_type: m(z)
            for q in y.extension: q.ClearField('json_name')
            return y.SerializeToString(deterministic=True)
        a,b=strip(g),strip(f); raw=bytes.fromhex(o['raw'])
        if a==b: ok+=1
        else: bad.append((f.name,'differs %d/%d'%(len(a),len(b))))
    print('files that compile back to the image\'s descriptor:',ok,'of',len(fs)); [print(x) for x in bad[:14]]; print('allow_alias not needed in',alias)
