import sys
# usage: genbs.py VA kind:off ... (in field-number order); kinds u64,u32,i32,bytes,str
va=sys.argv[1]; fields=[(a.split(':')+['1'])[:3] for a in sys.argv[2:]]
base='/home/claude/iblis-2r/work/'
s=open(base+'141409C30/candidate.cpp').read()
head=s[:s.index('class Object_141409C30')]
T={'u64':('::google::protobuf::uint64','UInt64Size','uint64',False),
   'u32':('::google::protobuf::uint32','UInt32Size','uint32',False),
   'i32':('::google::protobuf::int32','Int32Size','int32',False),
   'bytes':('::google::protobuf::string*','BytesSize','bytes',True),
   'bool':('bool',None,'bool',False),
   'dbl':('double',None,'double',False),
   'f32':('float',None,'float',False),
   'str':('::google::protobuf::string*','StringSize','string',True)}
acc=[];mem=[];body=[]
for i,(k,off,tg) in enumerate(fields):
    n=i+1; ty,fn,pk,ptr=T[k]
    acc.append(f"    inline bool has_field{n}() const {{ return (_has_bits_[0] & 0x{1<<i:08x}u) != 0; }}")
    if ptr: acc.append(f"    inline const ::google::protobuf::string& field{n}() const {{ return *field{n}_; }}")
    else: acc.append(f"    inline {ty} field{n}() const {{ return field{n}_; }}")
    mem.append((int(off,16),f"    {ty} field{n}_;   // {off}"))
    if fn is None:
        body.append(f"""    // optional {pk} field{n} = {n};
    if (has_field{n}()) {{
      total_size += {tg} + {dict(bool=1,double=8,float=4)[pk]};
    }}
""")
        continue
    body.append(f"""    // optional {pk} field{n} = {n};
    if (has_field{n}()) {{
      total_size += {tg} +
        ::google::protobuf::internal::WireFormatLite::{fn}(
          this->field{n}());
    }}
""")
mem.sort()
fields=[(k,o) for k,o,_ in fields]
cls=f"""class Object_{va} : public ::google::protobuf::MessageLite
{{
public:
{chr(10).join(acc)}
    inline const ::google::protobuf::string& unknown_fields() const {{ return _unknown_fields_; }}
    int ByteSize() const;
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

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {{
{chr(10).join(body)}
  }}
  total_size += unknown_fields().size();

  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}}
"""
open(base+va+'/candidate.cpp','w').write(head+cls)
