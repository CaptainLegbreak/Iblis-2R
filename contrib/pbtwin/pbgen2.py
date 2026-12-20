# usage: pbgen2.py VA acc1 reader1 acc2 reader2  -> work/VA/candidate.cpp from twin 0x14125B530's shape
import json,re,sys
r=json.load(open('build/registry.json'))['functions']
va=sys.argv[1]; pairs=[(sys.argv[2],sys.argv[3]),(sys.argv[4],sys.argv[5])]
K=lambda a:'0x%016X'%int(a,16)
decls=[];calls=[];seen=set()
for acc,rd in pairs:
    ka,kr=K(acc),K(rd)
    e=r.get(ka)
    if e and '::' in e['name']:
        cls,meth=e['name'].split('::'); ret=e['proto'].split('*')[0]
        d=f'class {ret};\nclass {cls}\n{{\npublic:\n    {ret}* {meth}();   // {ka}\n}};\n'
        a_expr=f'reinterpret_cast<{cls}*>(this)->{meth}()'
    elif e:
        ret,arg=re.match(r'(\w+)\*\((\w+)\*\)',e['proto']).groups()
        d=('' if ret=='void' else f'class {ret};\n')+('' if arg=='void' else f'class {arg};\n')+f'{ret}* {e["name"]}({arg}* pThis);   // {ka}\n'
        a_expr=f'{e["name"]}(reinterpret_cast<{arg}*>(this))'
    else:
        n='sub_%016X'%int(acc,16); d=f'void* {n}(void* pThis);   // {ka}\n'; a_expr=f'{n}(this)'
    er=r.get(kr); rn='sub_%016X'%int(rd,16)
    if er:
        A,B=re.match(r'bool\((\w+)\*,(\w+)\*\)',er['proto']).groups()
        d2=f'class {A};\nclass {B};\nbool {rn}({A}* input, {B}* value);   // {kr}\n'
        call=f'{rn}(reinterpret_cast<{A}*>(input), reinterpret_cast<{B}*>({a_expr}))'
    else:
        B='Message_%X'%int(rd,16)
        d2=f'class {B};\nbool {rn}(::google::protobuf::io::CodedInputStream* input, {B}* value);   // {kr}\n'
        call=f'{rn}(input, reinterpret_cast<{B}*>({a_expr}))'
    for x in (d,d2):
        if x not in seen: seen.add(x); decls.append(x)
    calls.append(call)
src=f'''// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it, two optional
// message fields (the shape of the verified 0x14125B530).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"

{chr(10).join(decls)}
class Object_{va} : public ::google::protobuf::Message
{{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() {{ return &_unknown_fields_; }}

    Object_{va}();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    void* field1_;
    void* field2_;
}};

// 0x{int(va,16):016X}
bool Object_{va}::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {{
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {{
      // optional message field1 = 1;
      case 1: {{
        if (tag == 10) {{
          DO_({calls[0]});
        }} else {{
          goto handle_unusual;
        }}
        if (input->ExpectTag(18)) goto parse_field2;
        break;
      }}

      // optional message field2 = 2;
      case 2: {{
        if (tag == 18) {{
         parse_field2:
          DO_({calls[1]});
        }} else {{
          goto handle_unusual;
        }}
        if (input->ExpectAtEnd()) goto success;
        break;
      }}

      default: {{
      handle_unusual:
        if (tag == 0 ||
            ::google::protobuf::internal::WireFormatLite::GetTagWireType(tag) ==
            ::google::protobuf::internal::WireFormatLite::WIRETYPE_END_GROUP) {{
          goto success;
        }}
        DO_(::google::protobuf::internal::WireFormat::SkipField(
              input, tag, mutable_unknown_fields()));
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
'''
open(f'work/{va}/candidate.cpp','w').write(src)
