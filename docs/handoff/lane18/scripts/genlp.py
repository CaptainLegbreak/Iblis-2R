import sys
# genlp.py VA field...   field = num:kind:off   (has-bit index = position in list)
# kinds: enum=V1.V2.. str bytes u32 i32 u64 bool f32 rmsg6d60
va=sys.argv[1]; F=[]
for a in sys.argv[2:]:
    p=a.split(':'); F.append((int(p[0]),p[1],int(p[2],16)))
src=open('/home/claude/iblis-2r/work/14152C520/candidate.cpp').read()
head=src[:src.index('bool sub_0000000140753F60')]
WT={'f64':1,'rmsgfb90':2,'enum':0,'u32':0,'i32':0,'u64':0,'bool':0,'f32':5,'str':2,'bytes':2,'rmsg6d60':2}
pre='';mem=[];acc=[];cases=[]
need=set()
for i,(n,k,off) in enumerate(F):
    kk=k.split('=')[0]; tag=n*8+WT[kk]
    nxt=None
    if i+1<len(F): nn,nk,_=F[i+1]; nxt=nn*8+WT[nk.split('=')[0]]
    hb=f"0x{1<<i:08x}u"
    if kk!='rmsg6d60': acc.append(f"    inline void set_has_field{n}() {{ _has_bits_[0] |= {hb}; }}")
    lbl='' if i==0 else f"         parse_field{n}:\n"
    if kk=='enum':
        vals=k.split('=')[1].split('.')
        pre+=f"// field {n}'s enum: values {', '.join(vals)}\ninline bool Message_{va}_Field{n}_IsValid(int value)\n{{\n    switch (value) {{\n"+''.join(f"      case {v}:\n" for v in vals)+"        return true;\n      default:\n        return false;\n    }\n}\n\n"
        mem.append((off,f"    int field{n}_;"))
        acc.append(f"    inline void set_field{n}(int value) {{\n      set_has_field{n}();\n      field{n}_ = value;\n    }}")
        body=f"""          int value;
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   int, ::google::protobuf::internal::WireFormatLite::TYPE_ENUM>(
                 input, &value)));
          if (Message_{va}_Field{n}_IsValid(value)) {{
            pThis->set_field{n}(value);
          }} else {{
            tUnknown.WriteVarint32({tag});
            tUnknown.WriteVarint32(value);
          }}
"""; ty='enum'
    elif kk in('str','bytes'):
        mem.append((off,f"    ::google::protobuf::string* field{n}_;"))
        acc.append(f"""    inline ::google::protobuf::string* mutable_field{n}() {{
      set_has_field{n}();
      if (field{n}_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {{
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field{n}_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }}
      return field{n}_;
    }}""")
        fn='ReadString' if kk=='str' else 'ReadBytes'
        body=f"          DO_(::google::protobuf::internal::WireFormatLite::{fn}(\n                input, pThis->mutable_field{n}()));\n"; ty='string' if kk=='str' else 'bytes'
    elif kk=='u32':
        need.add('u32'); mem.append((off,f"    ::google::protobuf::uint32 field{n}_;"))
        body=f"          DO_((sub_0000000140711F50(input, &pThis->field{n}_)));\n          pThis->set_has_field{n}();\n"; ty='uint32'
    elif kk=='i32':
        need.add('i32'); mem.append((off,f"    ::google::protobuf::int32 field{n}_;"))
        body=f"          DO_((sub_000000014071FC60(input, &pThis->field{n}_)));\n          pThis->set_has_field{n}();\n"; ty='int32'
    elif kk in ('u64','bool'):
        t={'u64':'::google::protobuf::uint64','bool':'bool'}[kk]; T={'u64':'TYPE_UINT64','bool':'TYPE_BOOL'}[kk]
        mem.append((off,f"    {t} field{n}_;"))
        body=f"          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<\n                   {t}, ::google::protobuf::internal::WireFormatLite::{T}>(\n                 input, &pThis->field{n}_)));\n          pThis->set_has_field{n}();\n"; ty={'u64':'uint64','bool':'bool'}[kk]
    elif kk=='f32':
        need.add('f32'); mem.append((off,f"    float field{n}_;"))
        body=f"          ::google::protobuf::uint32 temp;\n          DO_(sub_0000000140753F60(input, &temp));\n          pThis->field{n}_ = DecodeFloat_{va}(temp);\n          pThis->set_has_field{n}();\n"; ty='float'
    elif kk=='f64':
        need.add('f64'); mem.append((off,f"    double field{n}_;"))
        body=f"          ::google::protobuf::uint64 temp;\n          DO_(sub_0000000140A6C3F0(input, &temp));\n          pThis->field{n}_ = DecodeDouble_{va}(temp);\n          pThis->set_has_field{n}();\n"; ty='double'
    elif kk=='rmsgfb90':
        need.add('rmsg'); need.add('fb90'); mem.append((off,f"    Field_14133FB90 field{n}_;"))
        acc.append(f"    inline Object_14151BF90* add_field{n}() {{ return sub_000000014133FB90(&field{n}_); }}")
        body=f"          DO_(sub_00000001413F6D60(input, reinterpret_cast<Message_1413D2BF0*>(pThis->add_field{n}())));\n"; ty='Object_14151BF90'
    elif kk=='rmsg6d60':
        need.add('rmsg'); mem.append((off,f"    RepeatedPtrField_14015C740 field{n}_;"))
        acc.append(f"    inline Message_1413D2BF0* add_field{n}() {{ return sub_0000000140C7BBE0(&field{n}_); }}")
        body=f"          DO_(sub_00000001413F6D60(input, pThis->add_field{n}()));\n"; ty='Message_1413D2BF0'
    rep = kk in ('rmsg6d60','rmsgfb90')
    c=f"      // {'repeated' if rep else 'optional'} {ty} field{n} = {n};\n      case {n}: {{\n        if (tag == {tag}) {{\n{lbl}{body}        }} else {{\n          goto handle_unusual;\n        }}\n"
    if rep: c+=f"        if (input->ExpectTag({tag})) goto parse_field{n};\n"
    c+= (f"        if (input->ExpectTag({nxt})) goto parse_field{F[i+1][0]};\n" if nxt else "        if (input->ExpectAtEnd()) goto success;\n")+"        break;\n      }\n"
    cases.append(c)
if 'u32' in need: pre="bool sub_0000000140711F50(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140711F50\n"+pre
if 'i32' in need: pre="bool sub_000000014071FC60(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::int32* value);   // 0x000000014071FC60\n"+pre
if 'f32' in need: pre="bool sub_0000000140753F60(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140753F60\n\ninline float DecodeFloat_%s(::google::protobuf::uint32 nValue)\n{\n    union { float f; ::google::protobuf::uint32 i; } u;\n    u.i = nValue;\n    return u.f;\n}\n\n"%va+pre
if 'f64' in need: pre="bool sub_0000000140A6C3F0(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint64* value);   // 0x0000000140A6C3F0\n// iblis: differs ReadLittleEndian64 reads the raw 64 bits; the generated code decodes them into the double\n\ninline double DecodeDouble_%s(::google::protobuf::uint64 nValue)\n{\n    union { double f; ::google::protobuf::uint64 i; } u;\n    u.i = nValue;\n    return u.f;\n}\n\n"%va+pre
if 'fb90' in need: pre="class Object_14151BF90;\nstruct Field_14133FB90 { Object_14151BF90** ppElements; int nSize, nAllocated, nCapacity; };\nObject_14151BF90* sub_000000014133FB90(Field_14133FB90* p);   // 0x000000014133FB90\n\n"+pre
if 'rmsg' in need:
    pre="""class Message_1413D2BF0;
// protobuf's RepeatedPtrFieldBase: the elements, how many are in use, how many exist, the array's size
struct RepeatedPtrField_14015C740
{
    void** ppElements;   // 0x00
    int nSize;           // 0x08
    int nAllocated;      // 0x0C
    int nCapacity;       // 0x10
};
bool sub_00000001413F6D60(::google::protobuf::io::CodedInputStream* input, Message_1413D2BF0* value);   // 0x00000001413F6D60
Message_1413D2BF0* sub_0000000140C7BBE0(RepeatedPtrField_14015C740* pField);   // 0x0000000140C7BBE0

"""+pre
mem.sort()
out=head+pre+f"""struct Message_{va}
{{
    const void* pVtbl;
    void* pMetadata;
    char pad10[0x20];
    unsigned int _has_bits_[1];
    int _cached_size_;
{chr(10).join(m+f'   // 0x{o:x}' for o,m in mem)}
{chr(10).join(acc)}
}};

// 0x0000000{va}
bool sub_0000000{va}(Message_{va}* pThis, ::google::protobuf::io::CodedInputStream* input)
{{
    StringOutput_1413D2BF0 tUnknownString;
    tUnknownString.pVtbl = g_00000001417708F0;
    tUnknownString.pTarget = &pThis->pMetadata;
    CodedOutput_1413D2BF0 tUnknown(&tUnknownString);
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {{
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {{
{chr(10).join(cases)}
      default: {{
      handle_unusual:
        if (tag == 0 ||
            ::google::protobuf::internal::WireFormatLite::GetTagWireType(tag) ==
            ::google::protobuf::internal::WireFormatLite::WIRETYPE_END_GROUP) {{
          goto success;
        }}
        DO_(sub_0000000140A7C0B0(input, tag, &tUnknown));
        break;
      }}
    }}
  }}
success:
  return true;
failure:
  return false;
#undef DO_
}}
"""
open(f'/home/claude/iblis-2r/work/{va}/candidate.cpp','w').write(out)
