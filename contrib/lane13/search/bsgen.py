# bsgen.py VA file spec... : a lite message's ByteSize as protoc 2.6.1 writes it. spec: kind@offset[*tag] in has-bit order,
# '-' skips a bit; kinds: str u32 i32 enum bool f32 f64 u64 msg:VA(MessageSizeNoVirtual) ; rep:VA@off (after the others)
import sys
v,fn=sys.argv[1:3]; C='Object_'+v; pre='::google::protobuf::'; W=pre+'internal::WireFormatLite::'
D={'str':(pre+'string*',8),'u32':(pre+'uint32',4),'i32':(pre+'int32',4),'enum':('int',4),'u64':(pre+'uint64',8),'bool':('bool',1),'f32':('float',4),'f64':('double',8)}
acc=[];mem=[];body=[];reps=[];dec=[];n=0;kinds=[]
for a in sys.argv[3:]:
    if a=='-': n+=1; continue
    k,o=a.split('@'); tag=1
    if '*' in o: o,tag=o.split('*'); tag=int(tag)
    o=int(o,16); num=n+1; name='field%d'%num
    if ':' in k:
        k,m=k.split(':'); T='Child_%s'%m; d='class %s : public %sMessageLite\n{\n};\n'%(T,pre)
        s='template <>\nint WireFormatLite::MessageSizeNoVirtual<%s>(const %s& value);   // 0x%016X\n'%(T,T,int(m,16)); dec.append((d,s))
        if k=='rep':
            acc.append('    inline int %s_size() const { return %s_.size(); }\n    inline const %s& %s(int index) const { return %s_.Get(index); }'%(name,name,T,name,name)); mem.append((o,24,'%sRepeatedPtrField< %s > %s_;'%(pre,T,name)))
            reps.append('  // repeated .%s %s\n  total_size += %d * this->%s_size();\n  for (int i = 0; i < this->%s_size(); i++) {\n    total_size +=\n      %sMessageSizeNoVirtual(\n        this->%s(i));\n  }\n'%(T,name,tag,name,name,W,name)); n+=1; continue
        ty=T+'*'; z=8; e='MessageSizeNoVirtual'; ret='const %s& %s() const { return *%s_; }'%(T,name,name)
    else:
        ty,z=D[k]; e={'str':'StringSize','u32':'UInt32Size','i32':'Int32Size','enum':'EnumSize','u64':'UInt64Size'}.get(k); ret=('const %sstring& %s() const { return *%s_; }'%(pre,name,name)) if k=='str' else '%s %s() const { return %s_; }'%(ty,name,name)
    acc.append('    inline bool has_%s() const { return (_has_bits_[%d] & 0x%08xu) != 0; }\n    inline %s'%(name,n//32,1<<n%32,ret)); mem.append((o,z,'%s %s_;'%(ty,name)))
    kinds.append((n,'    // optional %s\n    if (has_%s()) {\n'%(name,name)+('      total_size += %d + %s;\n'%(tag,{'bool':'1','f32':'4','f64':'8'}[k]) if not e else '      total_size += %d +\n        %s%s(\n          this->%s());\n'%(tag,W,e,name))+'    }\n')); n+=1
grp={}
for b,s in kinds: grp.setdefault(b//8 if 1 else 0,[]).append((b,s))
for g,L in sorted(grp.items()):
    f=L[0][0]; body.append('  if (_has_bits_[%d / 32] & (0xffu << (%d %% 32))) {\n%s\n  }\n'%(f,f,'\n'.join(s for _,s in L)))
mem.sort(); at=0x38; ms=''
for o,z,d in mem:
    if o-at>=4 or (o>at and z<=o-at): ms+='    char pad_%X_[0x%X];\n'%(at,o-at)
    ms+='    %s   // 0x%02X\n'%(d,o); at=o+z
t='// A protobuf 2.6.1 lite message\'s ByteSize, as protoc writes it (unknown fields kept as a string).\n'+''.join('#include "google/protobuf/%s"\n'%h for h in('io/coded_stream.h','message_lite.h','wire_format_lite.h','generated_message_util.h','repeated_field.h','wire_format_lite_inl.h','io/coded_stream_ltcg.h'))+'\n'
if dec: t+='\n'.join(d for d,_ in dec)+'\nnamespace google {\nnamespace protobuf {\nnamespace internal {\n'+''.join(s for _,s in dec)+'}  // namespace internal\n}  // namespace protobuf\n}  // namespace google\n\n'
t+='class %s : public %sMessageLite\n{\npublic:\n%s\n    inline const %sstring& unknown_fields() const { return _unknown_fields_; }\n    int ByteSize() const;\nprivate:\n    %sstring _unknown_fields_;\n    %suint32 _has_bits_[%d];\n    mutable int _cached_size_;\n%s};\n\n'%(C,pre,'\n'.join(acc),pre,pre,pre,(n+31)//32,ms)
t+='// 0x%016X\nint %s::ByteSize() const\n{\n  int total_size = 0;\n\n%s%s\n  total_size += unknown_fields().size();\n\n  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();\n  _cached_size_ = total_size;\n  GOOGLE_SAFE_CONCURRENT_WRITES_END();\n  return total_size;\n}\n'%(int(v,16),C,'\n'.join(body),''.join(reps))
import os; os.makedirs('/home/claude/iblis-2r/work/'+v,exist_ok=True); open('/home/claude/iblis-2r/work/%s/%s.cpp'%(v,fn),'w').write(t)
