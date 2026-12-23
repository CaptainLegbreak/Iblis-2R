"""pbm2.py : whole parser unit from a field spec. gen(va, fields, hasbits_off, lite=False, rep_off..., decl='', name=...)
field: dict(n=number, k=kind, o=offset, b=has bit index or None, ...)
kinds: u32 i32 b str bytes ru32 fx32 msg(rd=expression text) rmsg(rd) raw(tags=[(tag,lines)], rep, mem=(type,size))"""
import sys; sys.path.insert(0,'/home/claude/scripts')
from pbmsg import *
import re
ST='''// non-original: internal linkage tells the compiler what link-time code generation knew, that no pointer reaches this global.
struct IAllocator;
static IAllocator* g_pAllocator;   // 0x0000000141F2E780
'''
RU='''bool sub_0000000140736280(%sio::CodedInputStream* input, %sRepeatedField< %suint32>* values);   // 0x0000000140736280
namespace google {
namespace protobuf {
template <> void RepeatedField<uint32>::Reserve(int new_size);   // 0x0000000140735FB0
}  // namespace protobuf
}  // namespace google

// WireFormatLite::ReadRepeatedPrimitive<uint32, TYPE_UINT32> of protobuf 2.6.1, with the out-of-line ReadPrimitive the
// image calls.
static inline bool ReadRepeatedPrimitive(int tag_size, %suint32 tag, %sio::CodedInputStream* input,
                                         %sRepeatedField< %suint32>* values)
{
  (void)tag_size;  // unused.
  %suint32 value;
  if (!sub_0000000140711F50(input, &value)) return false;
  values->Add(value);
  int elements_already_reserved = values->Capacity() - values->size();
  while (elements_already_reserved > 0 && input->ExpectTag(tag)) {
    if (!sub_0000000140711F50(input, &value)) return false;
    values->AddAlreadyReserved(value);
    elements_already_reserved--;
  }
  return true;
}

'''.replace('%s',P)
LITE=open('/home/claude/iblis-2r/queue/matched/1413BAC80/candidate.cpp').read()
LITE=LITE[LITE.index("// the string output stream's function table"):LITE.index('struct Msg_00000001413B9F80')]
WT={'u32':0,'i32':0,'b':0,'str':2,'bytes':2,'fx32':5,'msg':2,'rmsg':2,'rstr':2,'ru32':0,'i64':0,'u64':0}
SZ={'u32':4,'i32':4,'b':1,'str':8,'bytes':8,'fx32':4,'msg':8,'ru32':16,'rmsg':24,'rstr':24,'i64':8,'u64':8}
CT={'u32':P+'uint32','i32':P+'int32','b':'bool','str':P+'string*','bytes':P+'string*','fx32':P+'uint32','msg':'void*','rstr':P+'RepeatedPtrField< '+P+'string>','ru32':P+'RepeatedField< '+P+'uint32>','i64':P+'int64','u64':P+'uint64'}
def gen(va,fields,has,lite=False,decl='',static=True,utf8=True,this='pThis',about='',cached=None,extra_members=(),ltcg=False,unk=None,skip=None,sig=None,fi=False):
    mem=[(has,P+'uint32','_has_bits_[1]',4)]+[m for m in extra_members]
    if cached is not None: mem.append((cached,'int','_cached_size_',4))
    acc='';F=[];need=set()
    setb=lambda f:f'pThis->_has_bits_[0] |= 0x{1<<f["b"]:08X}u;'
    for f in fields:
        n,k=f['n'],f['k']; t=n<<3|(WT.get(k,0)); d=f'pThis->field{n}_'; need.add(k)
        if k=='raw':
            F.append((n,f.get('c',f'field{n}'),f['tags'],f.get('rep',0)))
            if 'mem' in f: mem.append((f['o'],f['mem'][0],f'field{n}_',f['mem'][1]))
            continue
        mem.append((f['o'],CT.get(k,f.get('ty')),f'field{n}_',f.get('sz',SZ[k])))
        rep=0
        if k in('u32','i32'):
            fn={'u32':'sub_0000000140711F50','i32':'sub_000000014071FC60'}[k]
            b=[f'          DO_({fn}(input, &{d}));','          '+setb(f)]
        elif k=='fx32': b=[f'          DO_(sub_0000000140753F60(input, &{d}));','          '+setb(f)]
        elif k in('b','i64','u64'): b=[prim(CT[k],{'b':'TYPE_BOOL','i64':'TYPE_INT64','u64':'TYPE_UINT64'}[k],d),'          '+setb(f)]
        elif k in('str','bytes'):
            b=[f'          DO_({WL}::Read{"String" if k=="str" else "Bytes"}(\n                input, pThis->mutable_field{n}()));']
            if k=='str' and f.get('utf8',utf8): b.append(f'          DO_({P}internal::WireFormat::VerifyUTF8StringNamedField(\n            *{d}, {P}internal::WireFormat::PARSE, "field{n}"));')
            dv=f.get('def'); em=f'&{P}internal::GetEmptyStringAlreadyInited()' if not dv else dv
            mk=f'new (pMemory) {P}string' if not f.get('init') else f'new (pMemory) {P}string({f["init"]})'
            acc+=f'''
    inline {P}string* mutable_field{n}() {{
      _has_bits_[0] |= 0x{1<<f["b"]:08X}u;
      if (field{n}_ == {em}) {{
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof({P}string), 16);
        field{n}_ = pMemory == NULL ? NULL : {mk};
      }}
      return field{n}_;
    }}
'''
        elif k=='rstr':
            rep=1; F.append((n,f'repeated string field{n}',[(t,[f'          DO_({WL}::ReadString(\n                input, reinterpret_cast<{P}string*>(sub_0000000140690780(reinterpret_cast<RepeatedPtrField_140690780*>(&{d})))));']+([f'          DO_({P}internal::WireFormat::VerifyUTF8StringNamedField(\n            pThis->field{n}(pThis->field{n}_size() - 1), {P}internal::WireFormat::PARSE, "field{n}"));'] if f.get('utf8',utf8) else []))],1))
            acc+=f'''
    inline int field{n}_size() const {{ return field{n}_.size(); }}
    inline const {P}string& field{n}(int index) const {{ GOOGLE_DCHECK_GE(index, 0); ElementAt tElement(field{n}_.data(), index); return *tElement; }}
'''
            continue
        elif k in('msg','rmsg'): b=[f'          DO_({f["rd"]});']; rep=k=='rmsg'
        elif k=='ru32':
            rep=1; F.append((n,f'repeated uint32 field{n}',[(t,[f'          DO_((ReadRepeatedPrimitive(1, {t}, input, &{d})));']),(t+2,[f'          DO_((sub_0000000140736280(input, &{d})));'])],1)); continue
        F.append((n,('repeated ' if rep else 'optional ')+{'u32':'uint32','i32':'int32','b':'bool','str':'string','fx32':'fixed32','msg':'message','rmsg':'message'}.get(k,k)+f' field{n}',[(t,b)],rep))
    mem.sort(key=lambda m:m[0]); lay='';pos=8; q=0
    for o,t,nm,s in mem:
        if o>pos: lay+=f'    char unk0x{pos:02X}[0x{o-pos:X}];\n'
        lay+=f'    {t} {nm};'.ljust(60)+f'// 0x{o:02X}\n'; pos=o+s
    h=HEAD+((LT.replace('#undef inline\n',TAIL.split('\n')[0]+'\n#undef inline\n')+TAIL.split('\n',1)[1]) if ltcg and fi else (LT if ltcg else '')+TAIL)
    pro=''
    if need&{'u32','ru32','raw'}: pro+=f'bool sub_0000000140711F50({P}io::CodedInputStream* input, {P}uint32* value);   // 0x0000000140711F50\n'
    if 'i32' in need: pro+=f'bool sub_000000014071FC60({P}io::CodedInputStream* input, {P}int32* value);   // 0x000000014071FC60\n'
    if 'fx32' in need: pro+=f'bool sub_0000000140753F60({P}io::CodedInputStream* input, {P}uint32* value);   // 0x0000000140753F60\n'
    if 'ru32' in need: pro+=RU
    if lite: pro+=LITE
    if 'rstr' in need: pro+=f'''// inferred: the last string is reached through an object that holds the array and the index (the array is loaded first)
struct ElementAt
{{
    const {P}string* const* ppElements;
    __int64 nIndex;
    ElementAt(const {P}string* const* pp, int n) : ppElements(pp), nIndex(n) {{}}
    const {P}string& operator*() const {{ return *ppElements[nIndex]; }}
}};
struct ProtoString_1413B9650;
struct RepeatedPtrField_140690780;
ProtoString_1413B9650* sub_0000000140690780(RepeatedPtrField_140690780* pField);   // 0x0000000140690780
'''
    s=(ST if static else '')+h+pro+decl
    s+=f'''
{about}struct Message_{va}
{{
    const void* pVtbl;                                      // 0x00
{lay}{acc}}};

// 0x{int(va,16):016X}
'''
    p=parser(sig or f'bool sub_{int(va,16):016X}(Message_{va}* pThis, {P}io::CodedInputStream* input)',F,unk or f'&pThis->_unknown_fields_')
    if lite:
        p=re.sub(r'DO_\(::google::protobuf::internal::WireFormat::SkipField\(\n +input, tag, .*?\)\);','DO_(sub_0000000140A7C0B0(input, tag, &tUnknown));',p)
        p=p.replace('{\n#define DO_','{\n    StringOutput_1413D2BF0 tUnknownString;\n    tUnknownString.pVtbl = g_00000001417708F0;\n    tUnknownString.pTarget = &pThis->pMetadata;\n    CodedOutput_1413D2BF0 tUnknown(&tUnknownString);\n#define DO_',1)
    if skip: p=re.sub(r'(        \}\n)(        DO_\(::google::protobuf::internal::WireFormat::SkipField)',lambda m:m[1]+skip+m[2],p)
    open(f'/home/claude/iblis-2r/work/{va}/a.cpp','w').write(s+p)
