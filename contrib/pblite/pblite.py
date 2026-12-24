"""Drafts a protobuf *lite* message's SerializeWithCachedSizes from its code: pblite.py <VA> [--try]"""
import re,subprocess,sys
import os
R=os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); sys.path.insert(0,R+'/tools'); os.chdir(R)
import pbgen
va=sys.argv[1].upper().replace('0X','').lstrip('0'); VA=int(va,16)
ins=[(a,m,o) for a,m,o in pbgen.code(VA)]
WR={0x140A02780:('Fixed32','uint32',4),0x140A02810:('Float','float',4),0x140A028B0:('String','string',8),0x140A02B90:('Bytes','string',8),
    0x140A02A20:('StringMaybeAliased','string',8),0x140A02D00:('BytesMaybeAliased','string',8)}
TAGW,V64,RAW,LE64=0x1409F1D20,0x1409F1F00,0x1409F1B30,0x1409F1BE0
R32={}
for q,d,w,b in [('rax','eax','ax','al'),('rbx','ebx','bx','bl'),('rcx','ecx','cx','cl'),('rdx','edx','dx','dl'),('rsi','esi','si','sil'),('rdi','edi','di','dil'),('rbp','ebp','bp','bpl')]+[('r%d'%i,'r%dd'%i,'r%dw'%i,'r%db'%i) for i in range(8,16)]:
    for x in (q,d,w,b): R32[x]=q
num=lambda s:int(s,0)
skip=False; MAYBE=[]
this={'rcx'}; fields=[]; bits={}; const={}; cur=None; loop=None; dflt=None; lastglobal=None
val=None; pend=None; raws=[]; arr={}
def bad(m,a): raise SystemExit('ValueError: %s at 0x%X'%(m,a))
def add(**k):
    global cur,val,pend
    k['bit']=None if loop is not None else cur; k['rep']=loop is not None
    if loop is not None: k['off']=loop
    fields.append(k); val=None; pend=None
i=0; loopend=None
for n,(a,m,o) in enumerate(ins):
    ops=[x.strip() for x in o.split(',')] if o else []
    if loop is not None and loopend is not None and a>=loopend: loop=None; loopend=None
    mem=re.search(r'\[(\w+)(?: \+ (0x[0-9a-f]+|\d+))?\]',o); mb=mem and mem.group(1); mo=num(mem.group(2) or '0') if mem else 0
    onthis=mb in this
    if m=='mov' and len(ops)==2 and ops[1]=='rcx' and 'rcx' in this and ops[0] in R32 and n<14: this.add(ops[0]); continue
    if m=='call' or (m=='jmp' and '[' not in o and not (VA<=num(o)<ins[-1][0]+8)):
        t=None if '[' in o else num(o)
        this.discard('rcx') if len(this)>1 else None
        if t in WR:
            k=WR[t]; f=const.get('rcx')
            if f is None: bad('no field number',a)
            add(num=f,kind=k[0],ctype=k[1],size=k[2],off=val and val[0])
        elif t==TAGW and skip: skip=False
        elif t==TAGW:
            if pend is None:
                tg=const.get('rdx')
                if tg is None: bad('no constant tag',a)
                pend=dict(tag=tg,val=val,start=n,neg=False,setne=False,sar=False)
            else:
                w=pend['tag']&7; v=pend['val']
                if w==0:
                    if pend.get('signed'): pass
                    elif pend['setne']: add(num=pend['tag']>>3,kind='Bool',ctype='bool',size=1,off=v and v[0])
                    elif pend['neg']: pend['signed']=True; pend['signed_at']=n
                    elif pend['sar']: add(num=pend['tag']>>3,kind='SInt32',ctype='int32',size=4,off=v and v[0])
                    else: add(num=pend['tag']>>3,kind='UInt32',ctype='uint32',size=4,off=v and v[0])
                elif w==2:
                    pend['sizewritten']=True
                    if not pend.get('msg'): bad('packed field',a)
                else: bad('wire type %d'%w,a)
        elif t==V64:
            if pend is None: bad('varint64 without tag',a)
            v=pend['val']
            if pend['neg'] and not pend.get('signed'): skip=True
            if pend.get('signed') or pend['neg']: add(num=pend['tag']>>3,kind='Int32',ctype='int32',size=4,off=v and v[0])
            else: add(num=pend['tag']>>3,kind='SInt64' if pend['sar'] else 'UInt64',ctype='int64' if pend['sar'] else 'uint64',size=8,off=v and v[0])
        elif t==LE64:
            v=pend['val']; dbl=v and v[1]=='f'
            add(num=pend['tag']>>3,kind='Double' if dbl else 'Fixed64',ctype='double' if dbl else 'uint64',size=8,off=v and v[0])
        elif t==RAW: raws.append(a)
        elif t is None and mb and mo in(0x58,0x48,0x50):
            if mo==0x50: MAYBE.append(a); continue
            if pend: pend['msg']=True
            if mo==0x48:
                v=pend['val']; add(num=pend['tag']>>3,kind='Message',ctype='message',size=8,off=v and v[0],default=dflt); dflt=None
        else: bad('unknown call %s'%o,a)
        for r in('rcx','rdx','rax','r8','r9'): const.pop(r,None)
        continue
    if m=='cmp' and onthis and 'dword' in o and mo>=0x38:
        nx=ins[n+1:n+6]; jl=[x for x in nx if x[1]=='jle']
        if jl and loop is None: loop=mo-8; loopend=num(jl[0][2]); cur=None
        elif loop is None and re.match(r'^(0x[0-9a-f]+|\d+)$',ops[1]) and num(ops[1])>0: bad('oneof',a)
        continue
    if m=='test' and onthis and 'byte' in o and 0x30<=mo<0x38:
        cur=(mo-0x30)*8+{1<<k:k for k in range(8)}.get(num(ops[1]),99); continue
    if m=='test' and len(ops)==2 and ops[1]=='1' and R32.get(ops[0]) in bits: cur=bits[R32[ops[0]]]; continue
    if m=='test' and len(ops)==2 and ops[0]==ops[1]: 
        if pend and pend['val'] and R32.get(ops[0])==pend['val'][2] and ins[n+1][1] in('js','jl','jns') : pend['neg']=True
        elif ins[n+1][1] in('js','jl','jns') and val and R32.get(ops[0])==val[2]: val=val+('neg',)
        continue
    if m in('js','jns') and pend: pend['neg']=True; continue
    if m=='setne' and pend: pend['setne']=True; continue
    if m=='sar' and pend: pend['sar']=True; continue
    if m=='shr' and R32.get(ops[0]) in bits: bits[R32[ops[0]]]+=num(ops[1]) if len(ops)>1 else 1; continue
    if ops and ops[0] in R32 and m in('mov','lea','xor','movzx','movsxd','movsx'):
        d=R32[ops[0]]; bits_src=bits.get(R32.get(ops[1])) if len(ops)>1 else None
        if d in this and not onthis and d!='rcx': pass
        const.pop(d,None)
        if m=='xor' and ops[0]==ops[1]: const[d]=0
        elif m=='mov' and re.match(r'^(0x[0-9a-f]+|\d+)$',ops[1]): const[d]=num(ops[1])
        elif m=='mov' and ops[1] in R32 and R32[ops[1]] in const: const[d]=const[R32[ops[1]]]
        elif m=='lea' and mb and R32.get(mb) in const: const[d]=const[R32[mb]]+mo
        if m=='mov' and onthis and 'dword' in o and mo in(0x30,0x34) : bits[d]=(mo-0x30)*8
        elif m=='mov' and ops[1] in R32 and bits_src is not None: bits[d]=bits_src
        else: bits.pop(d,None)
        if mem and mb=='rip':
            nxt=ins[n+1][0]; lastglobal=(d,nxt+mo)
            if '-' in o: lastglobal=(d,nxt-num(re.search(r'- (0x[0-9a-f]+)',o).group(1)))
        elif mem and lastglobal and mb==lastglobal[0]: dflt=lastglobal[1]; lastglobal=None
        elif onthis and mo>=0x38:
            w={'byte':1,'word':2,'dword':4,'qword':8}[re.search(r'(byte|dword|word|qword) ptr',o).group(1)]
            val=(mo,'i',d,w)
        if d=='rcx': this.discard('rcx')
        continue
    if m in('movss','movsd') and onthis: val=(mo,'f',ops[0],8 if m=='movsd' else 4); continue
if not raws: bad('no unknown-field string at the end',VA)
for f in fields:
    if f['kind']=='Message' and MAYBE: f['kind']='MessageMaybeToArray'
G='::google::protobuf::'; T={'uint32':G+'uint32','int32':G+'int32','uint64':G+'uint64','int64':G+'int64','bool':'bool','string':G+'string','float':'float','double':'double','message':G+'MessageLite'}
own=[f['default'] for f in fields if f.get('default')]
C='Message_'+va; acc=[]; memb=[]; body=[]; names=set()
for f in fields:
    if f['off'] is None: bad('field %d has no offset'%f['num'],VA)
    nm='field%d'%f['num']; t=T[f['ctype']]; ref=f['ctype'] in('string','message'); ct='const %s&'%t if ref else t
    W='%sinternal::WireFormatLite::Write%s'%(G,f['kind'])
    if f['rep']:
        acc+=['    inline int %s_size() const { return %s_.size(); }'%(nm,nm),'    inline %s %s(int index) const { return %s_.Get(index); }'%(ct,nm,nm)]
        memb.append((f['off'],0x18 if ref else 0x10,'%sRepeated%sField< %s > %s_;'%(G,'Ptr' if ref else '',t,nm)))
        body+=['  // repeated %s %s = %d;'%(f['kind'],nm,f['num']),'  for (int i = 0; i < this->%s_size(); i++) {'%nm,'    %s('%W,'      %d, this->%s(i), output);'%(f['num'],nm),'  }','']
    else:
        if f['bit'] is None: bad('field %d has no has-bit'%f['num'],VA)
        b=f['bit']; acc.append('    inline bool has_%s() const { return (_has_bits_[%d] & 0x%08xu) != 0; }'%(nm,b//32,1<<b%32))
        store={'string':'*%s_'%nm,'message':'%s_ != NULL ? *%s_ : *default_instance_->%s_'%(nm,nm,nm) if f.get('default') else '*%s_'%nm}.get(f['ctype'],nm+'_')
        acc.append('    inline %s %s() const { return %s; }'%(ct,nm,store))
        memb.append((f['off'],f['size'],'%s%s %s_;'%(t,'*' if ref else '',nm)))
        body+=['  // optional %s %s = %d;'%(f['kind'],nm,f['num']),'  if (has_%s()) {'%nm,'    %s('%W,'      %d, this->%s(), output);'%(f['num'],nm),'  }','']
memb.sort(); first=memb[0][0] if memb else 0x38
nb=max([f['bit'] or 0 for f in fields]+[0])//32+1
at=0x30+4*nb+4; ml=[]
for off,sz,t in memb:
    if off<at: bad('members overlap at +0x%X'%off,VA)
    al=8 if sz in(0x18,0x10) else sz
    if (at+al-1)//al*al!=off: ml.append('    char aUnknown%03X[0x%X - 0x%X];'%(at,off,at))
    ml.append('    %s   // 0x%02X'%(t,off)); at=off+sz
L=['// A protobuf 2.6 lite message\'s SerializeWithCachedSizes as protoc 2.6.1 writes it (drafted from the tags, the has-bits','// and the writers of the original); a lite message keeps its unknown fields as a string.']
L+=['#include "google/protobuf/%s"'%h for h in('io/coded_stream.h','message_lite.h','wire_format_lite.h','repeated_field.h','wire_format_lite_inl.h','wire_format_lite_ltcg.h')]+['']
if any(f['kind']=='Message' for f in fields):
    L+=['namespace google {','namespace protobuf {','namespace internal {','','// wire_format_lite.cc\'s, inlined by link-time code generation','__forceinline void WireFormatLite::WriteMessage(int field_number,','                                                const MessageLite& value,','                                                io::CodedOutputStream* output) {',
        '  WriteTag(field_number, WIRETYPE_LENGTH_DELIMITED, output);','  const int size = value.GetCachedSize();','  output->WriteVarint32(size);','  value.SerializeWithCachedSizes(output);','}','','}  // namespace internal','}  // namespace protobuf','}  // namespace google','']
L+=['class %s : public ::google::protobuf::MessageLite'%C,'{','public:']+acc+['    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }']
if own: L.append('    static %s* default_instance_;   // 0x%016X'%(C,own[0]))
L+=['    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;','private:','    ::google::protobuf::string _unknown_fields_;','    ::google::protobuf::uint32 _has_bits_[%d];'%nb,'    mutable int _cached_size_;']+ml+['};','','// 0x%016X'%VA,'void %s::SerializeWithCachedSizes('%C,'    ::google::protobuf::io::CodedOutputStream* output) const {']+body+['  output->WriteRaw(unknown_fields().data(),','                   static_cast<int>(unknown_fields().size()));','}','']
os.makedirs('work/'+va,exist_ok=True)
if '--print' in sys.argv: print('\n'.join(L)); sys.exit()
open('work/%s/pblite_draft.cpp'%va,'w').write('\n'.join(L)); print('wrote draft: %d fields'%len(fields))
if '--try' in sys.argv:
    open('work/%s/candidate.cpp'%va,'w').write('\n'.join(L))
    o=subprocess.run(['env','-u','TMPDIR','python3','tools/match.py','0x'+va,'--scratch'],capture_output=True,text=True).stdout; print(o)
