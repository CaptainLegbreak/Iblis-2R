import sys
# genbs2.py VA field... ; field = kind:off[:tagsize]; position = has-bit index = field number
# kinds: u64 u32 i32 bytes str bool dbl f32 | rbytes rstr (repeated string) | r6e80 (repeated Child_14140D320 via 0x1413F6E80)
# | msg@ADDR@GLOBAL (optional message, out-of-line child ByteSize at ADDR, default instance GLOBAL)
va=sys.argv[1]; F=[]
for a in sys.argv[2:]:
    p=a.split(':'); F.append((p[0],int(p[1],16),p[2] if len(p)>2 else '1'))
base='/home/claude/iblis-2r/work/'
s=open(base+'141409C30/candidate.cpp').read()
head=s[:s.index('class Object_141409C30')]
NS0='namespace google {\nnamespace protobuf {\nnamespace internal {\n'; NS1='}  // namespace internal\n}  // namespace protobuf\n}  // namespace google\n'
SC={'u64':('::google::protobuf::uint64','UInt64Size','uint64'),'u32':('::google::protobuf::uint32','UInt32Size','uint32'),
    'i32':('::google::protobuf::int32','Int32Size','int32'),'bytes':(None,'BytesSize','bytes'),'str':(None,'StringSize','string'),
    'bool':('bool',1,'bool'),'dbl':('double',8,'double'),'f32':('float',4,'float')}
pre='';acc=[];mem=[];groups={};reps=[];static=''
for i,(k,off,tg) in enumerate(F):
    n=i+1; bit=f"(_has_bits_[0] & 0x{1<<i:08x}u) != 0"
    if k in SC:
        ty,fn,pk=SC[k]
        acc.append(f"    inline bool has_field{n}() const {{ return {bit}; }}")
        if ty is None:
            acc.append(f"    inline const ::google::protobuf::string& field{n}() const {{ return *field{n}_; }}"); mem.append((off,f"    ::google::protobuf::string* field{n}_;   // 0x{off:x}"))
        else:
            acc.append(f"    inline {ty} field{n}() const {{ return field{n}_; }}"); mem.append((off,f"    {ty} field{n}_;   // 0x{off:x}"))
        if isinstance(fn,int): b=f"    // optional {pk} field{n} = {n};\n    if (has_field{n}()) {{\n      total_size += {tg} + {fn};\n    }}\n"
        else: b=f"    // optional {pk} field{n} = {n};\n    if (has_field{n}()) {{\n      total_size += {tg} +\n        ::google::protobuf::internal::WireFormatLite::{fn}(\n          this->field{n}());\n    }}\n"
        groups.setdefault(i//8,[]).append((i,b))
    elif k.startswith('msg@') or k.startswith('mspec@'):
        _,addr,g=k.split('@'); t=f'Message_{addr}'
        if k.startswith('mspec@') and f'class {t} ' not in pre:
            pre+=f"class {t} : public ::google::protobuf::MessageLite\n{{\n}};\n\n"+NS0+f"template <>\nint WireFormatLite::MessageSizeNoVirtual<{t}>(const {t}& value);   // 0x0000000{addr}\n"+NS1+"\n"
        if f'class {t} ' not in pre: pre+=f"class {t} : public ::google::protobuf::MessageLite\n{{\npublic:\n    int ByteSize() const;   // 0x0000000{addr}\n}};\n\n"+NS0+f"template <>\n__forceinline int WireFormatLite::MessageSizeNoVirtual<{t}>(const {t}& value) {{\n  return LengthDelimitedSize(value.{t}::ByteSize());\n}}\n"+NS1+"\n"
        acc.append(f"    inline bool has_field{n}() const {{ return {bit}; }}")
        acc.append(f"    inline const {t}& field{n}() const {{\n      return field{n}_ != NULL ? *field{n}_ : *default_instance_->field{n}_;\n    }}")
        static=f"    static Object_{va}* default_instance_;   // 0x0000000{g}\n"
        mem.append((off,f"    {t}* field{n}_;   // 0x{off:x}"))
        b=f"    // optional .{t} field{n} = {n};\n    if (has_field{n}()) {{\n      total_size += {tg} +\n        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(\n          this->field{n}());\n    }}\n"
        groups.setdefault(i//8,[]).append((i,b))
    elif k in ('rbytes','rstr'):
        fn='BytesSize' if k=='rbytes' else 'StringSize'; pk='bytes' if k=='rbytes' else 'string'
        acc.append(f"    inline int field{n}_size() const {{ return field{n}_.size(); }}\n    inline const ::google::protobuf::string& field{n}(int index) const {{ return field{n}_.Get(index); }}")
        mem.append((off,f"    ::google::protobuf::RepeatedPtrField< ::google::protobuf::string> field{n}_;   // 0x{off:x}"))
        reps.append(f"  // repeated {pk} field{n} = {n};\n  total_size += {tg} * this->field{n}_size();\n  for (int i = 0; i < this->field{n}_size(); i++) {{\n    total_size += ::google::protobuf::internal::WireFormatLite::{fn}(\n      this->field{n}(i));\n  }}\n\n")
    elif k.startswith('rspec@'):
        addr=k.split('@')[1]; t=f'Message_{addr}'
        pre+=f"class {t} : public ::google::protobuf::MessageLite\n{{\n}};\n\n"+NS0+f"template <>\nint WireFormatLite::MessageSizeNoVirtual<{t}>(const {t}& value);   // 0x0000000{addr}\n"+NS1+"\n"
        acc.append(f"    inline int field{n}_size() const {{ return field{n}_.size(); }}\n    inline const {t}& field{n}(int index) const {{ return field{n}_.Get(index); }}")
        mem.append((off,f"    ::google::protobuf::RepeatedPtrField< {t} > field{n}_;   // 0x{off:x}"))
        reps.append(f"  // repeated .{t} field{n} = {n};\n  total_size += {tg} * this->field{n}_size();\n  for (int i = 0; i < this->field{n}_size(); i++) {{\n    total_size +=\n      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(\n        this->field{n}(i));\n  }}\n\n")
    elif k.startswith('imsg@'):
        _,g,spec=k.split('@'); t=f'Message_{va}Child{n}'
        import subprocess,tempfile
        args=[x.replace('=',':0x').replace('~',':') for x in spec.split(',')]
        sub=subprocess.run(['python3','/home/claude/scripts/genbs2.py','__child__']+args,capture_output=True,text=True)
        csrc=open(base+'__child__/candidate.cpp').read()
        csrc=csrc[csrc.index('class Object___child__'):].replace('Object___child__',t).replace('// 0x0000000__child__\nint ','// inlined into its caller (no out-of-line copy is known)\ninline int ')
        pre+=csrc+'\n'
        acc.append(f"    inline bool has_field{n}() const {{ return {bit}; }}")
        acc.append(f"    inline const {t}& field{n}() const {{\n      return field{n}_ != NULL ? *field{n}_ : *default_instance_->field{n}_;\n    }}")
        static=f"    static Object_{va}* default_instance_;   // 0x0000000{g}\n"
        mem.append((off,f"    {t}* field{n}_;   // 0x{off:x}"))
        b=f"    // optional .{t} field{n} = {n};\n    if (has_field{n}()) {{\n      total_size += {tg} +\n        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(\n          this->field{n}());\n    }}\n"
        groups.setdefault(i//8,[]).append((i,b))
    elif k.startswith('rimsg@'):
        spec=k.split('@')[1]; t=f'Message_{va}Child{n}'
        import subprocess
        args=[x.replace('=',':0x').replace('~',':') for x in spec.split(',')]
        subprocess.run(['python3','/home/claude/scripts/genbs2.py','__child__']+args,check=True)
        csrc=open(base+'__child__/candidate.cpp').read()
        csrc=csrc[csrc.index('class Object___child__'):].replace('Object___child__',t).replace('// 0x0000000__child__\nint ','// inlined into its caller (no out-of-line copy is known)\ninline int ')
        pre+=csrc+'\n'
        acc.append(f"    inline int field{n}_size() const {{ return field{n}_.size(); }}\n    inline const {t}& field{n}(int index) const {{ return field{n}_.Get(index); }}")
        mem.append((off,f"    ::google::protobuf::RepeatedPtrField< {t} > field{n}_;   // 0x{off:x}"))
        reps.append(f"  // repeated .{t} field{n} = {n};\n  total_size += {tg} * this->field{n}_size();\n  for (int i = 0; i < this->field{n}_size(); i++) {{\n    total_size +=\n      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(\n        this->field{n}(i));\n  }}\n\n")
    elif k=='ru32':
        acc.append(f"    inline int field{n}_size() const {{ return field{n}_.size(); }}\n    inline ::google::protobuf::uint32 field{n}(int index) const {{ return field{n}_.Get(index); }}")
        mem.append((off,f"    ::google::protobuf::RepeatedField< ::google::protobuf::uint32 > field{n}_;   // 0x{off:x}"))
        reps.append(f"  // repeated uint32 field{n} = {n};\n  {{\n    int data_size = 0;\n    for (int i = 0; i < this->field{n}_size(); i++) {{\n      data_size += ::google::protobuf::internal::WireFormatLite::\n        UInt32Size(this->field{n}(i));\n    }}\n    total_size += {tg} * this->field{n}_size() + data_size;\n  }}\n\n")
    elif k=='r6e80':
        if 'Child_14140D320' not in pre:
            pre+="class Child_14140D320 : public ::google::protobuf::MessageLite\n{\n};\n\n"+NS0+"template <>\nint WireFormatLite::MessageSizeNoVirtual<Child_14140D320>(const Child_14140D320& value);   // 0x00000001413F6E80\n"+NS1+"\n"
        acc.append(f"    inline int field{n}_size() const {{ return field{n}_.size(); }}\n    inline const Child_14140D320& field{n}(int index) const {{ return field{n}_.Get(index); }}")
        mem.append((off,f"    ::google::protobuf::RepeatedPtrField< Child_14140D320 > field{n}_;   // 0x{off:x}"))
        reps.append(f"  // repeated .Child_14140D320 field{n} = {n};\n  total_size += {tg} * this->field{n}_size();\n  for (int i = 0; i < this->field{n}_size(); i++) {{\n    total_size +=\n      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(\n        this->field{n}(i));\n  }}\n\n")
    else: raise SystemExit('kind '+k)
mem.sort()
body=''
for g in sorted(groups):
    first=groups[g][0][0]
    body+=f"  if (_has_bits_[{first} / 32] & (0xffu << ({first} % 32))) {{\n"+'\n'.join(b for _,b in groups[g])+"\n  }\n"
body+=''.join(reps)
out=head+pre+f"""class Object_{va} : public ::google::protobuf::MessageLite
{{
public:
{chr(10).join(acc)}
    inline const ::google::protobuf::string& unknown_fields() const {{ return _unknown_fields_; }}
{static}    int ByteSize() const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
{chr(10).join(m for _,m in mem)}
}};

// 0x0000000{va}
int Object_{va}::ByteSize() const
{{
  int total_size = 0;

{body}  total_size += unknown_fields().size();

  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}}
"""
open(base+va+'/candidate.cpp','w').write(out)
