"""gen1/ (patched protoc 2.6.0 output) -> pt/, and the full protobuf headers -> ov/, both as this project includes them"""
import os,sys
H=os.path.dirname(os.path.abspath(__file__));R=os.path.dirname(os.path.dirname(H));W=os.environ.get('PB_WORK',R+'/work/protobuf')   # see README.md
sys.path.insert(0,H)
import re,os,shutil,json
B=W+'/';S=B+'protobuf-2.6.0/src/google/protobuf/';O=B+'ov/google/protobuf/';I=B+'base/Source/Include/google/protobuf/'
def fix(s):
    s=re.sub(r'= new ::std::string;','= ::google::protobuf::internal::NewString();',s)
    s=re.sub(r'#include <(google/protobuf/[^>]+)>',r'#include "\1"',s)
    return re.sub(r'(::)?\bstd::string\b','::google::protobuf::string',s)
for h in ('message_lite.h','repeated_field.h','generated_message_util.h','wire_format_lite.h','wire_format_lite_inl.h','wire_format_lite_ltcg.h','wire_format_ltcg.h','wire_format_lite_array_ltcg.h','io/coded_stream.h','io/coded_stream_ltcg.h'):
    shutil.copy(I+h,O+h)
# unknown_field_set.h: Blizzard's vector, the inlined ClearFallback, field_count out of line
s=fix(open(S+'unknown_field_set.h').read())
s=s.replace('#include <vector>','#include <vector>\n#include "D2R/BlzVector.h"').replace('vector<UnknownField>* fields_','::BlzVector<UnknownField>* fields_')
s=s.replace('  inline int field_count() const;','''  inline int field_count() const;   // out of line in this image (0x140A6C3E0): wire_format_ltcg.h

  // For field_count's out-of-line copy (wire_format_ltcg.h).
  inline bool empty_fields() const { return fields_ == NULL; }
  inline int field_vector_size() const { return static_cast<int>(fields_->size()); }''')
s=s.replace('''inline int UnknownFieldSet::field_count() const {
  return (fields_ == NULL) ? 0 : fields_->size();
}
''','')
s=s.replace('  ~UnknownFieldSet();','  ~UnknownFieldSet();   // 0x0000000140A7CCF0').replace('  void Delete();','  void Delete();   // 0x0000000140A7D770').replace('  void AddVarint(int number, uint64 value);','  void AddVarint(int number, uint64 value);   // 0x0000000140A7D050')
s=s.replace('inline bool UnknownFieldSet::empty() const','''// unknown_field_set.cc's, inlined into every generated Clear by LTCG
inline void UnknownFieldSet::ClearFallback() {
  GOOGLE_DCHECK(fields_ != NULL);
  for (int i = 0; i < fields_->size(); i++) {
    (*fields_)[i].Delete();
  }
  fields_->clear();
}

inline bool UnknownFieldSet::empty() const''',1)
open(O+'unknown_field_set.h','w').write(s)
open(B+'ov/D2R/BlzVector.h','w').write('''// The part of Blizzard's vector protobuf's inline code uses: the elements, their number, the capacity.
#pragma once

template <class T>
struct BlzVector
{
    T* pData;                       // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10

    unsigned long long size() const { return nSize; }
    bool empty() const { return nSize == 0; }
    void clear() { nSize = 0; }
    T& operator[](unsigned long long nIndex) { return pData[nIndex]; }
    const T& operator[](unsigned long long nIndex) const { return pData[nIndex]; }
};
''')
# wire_format.h: the full header with the repo's own declarations and addresses
s=fix(open(S+'wire_format.h').read());r=open(I+'wire_format.h').read()
for n in ('SkipField','SerializeUnknownFields','SerializeUnknownFieldsToArray','ComputeUnknownFieldsSize'):
    m=re.search(r'^  static[^;]*\b%s\([^;]*;'%n,s,re.M)
    l=re.search(r'^  static[^;]*\b%s\([^\n]*'%n,r,re.M).group(0)
    assert m,n
    s=s.replace(m.group(0),l,1)
m=re.search(r'^  static void VerifyUTF8StringNamedField\([^;]*;',s,re.M);assert m
i=r.index('  // Blizzard\'s build fails');j=r.index('  }\n',i)+4
s=s.replace(m.group(0),r[i:j].rstrip(),1)
s=re.sub(r'^inline void WireFormat::VerifyUTF8StringNamedField\(.*?^\}\n','',s,flags=re.M|re.S)
open(O+'wire_format.h','w').write(s)
# message.h, message.cc's destructor inlined
s=fix(open(S+'message.h').read())
s=s.replace('  virtual ~Message();','  // message.cc has it out of line (an empty body); LTCG inlined it into every derived destructor\n  virtual ~Message() {}')
r=open(I+'message.h').read()
for l in r.split('\n'):
    m=re.match(r'\s*(.*?;)\s*// (0x[0-9A-F]{16})$',l)
    if not m: continue
    d=re.sub(r'^virtual ','',m.group(1));k=[x for x in s.split('\n') if x.strip() in(d,'virtual '+d)]
    if len(k)==1: s=s.replace(k[0]+'\n',k[0]+'   // '+m.group(2)+'\n',1)
    else: print('message.h: no place for',d)
open(O+'message.h','w').write(s)
for h in ('descriptor.h','extension_set.h','generated_enum_reflection.h','generated_message_reflection.h','reflection_ops.h','service.h','descriptor.pb.h'):
    open(O+h,'w').write(fix(open(S+h).read()))
PAD=json.load(open(B+'pad.json')) if os.path.exists(B+'pad.json') else {}
LT='#include "google/protobuf/generated_ltcg.h"\n'
open(O+'generated_ltcg.h','w').write('''// What link-time code generation inlined into every generated message function: include it where a .pb.cc includes
// protobuf's own headers. IBLIS_PLAIN leaves the library's functions out of line, IBLIS_READ inlines the readers.
#pragma once
#include "D2R/Allocator.h"

// The plain operator new, which LTCG inlined into every `new` of a message.
void* operator new(size_t nSize) noexcept(false)
{
    return GetAllocator()->Allocate(nSize, 16);
}

// delete [], inlined where a repeated field frees its elements' array
void operator delete[](void* pMemory) noexcept
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}

#ifndef IBLIS_CTOR
#define IBLIS_CTOR
#endif
#ifndef IBLIS_DTOR
#define IBLIS_DTOR
#endif
#ifndef IBLIS_SHCTOR
#define IBLIS_SHCTOR
#endif
#ifndef IBLIS_SHDTOR
#define IBLIS_SHDTOR
#endif
// the message helpers stay out of line unless a unit says otherwise
#ifndef IBLIS_MSG_READ
#define IBLIS_MSG_READ __declspec(noinline)
#endif
#ifndef IBLIS_MSG_TOARRAY
#define IBLIS_MSG_TOARRAY __declspec(noinline)
#endif
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"
#ifndef IBLIS_PLAIN
#include "google/protobuf/wire_format_lite_ltcg.h"
#include "google/protobuf/wire_format_ltcg.h"
#include "google/protobuf/wire_format_lite_array_ltcg.h"
#endif
#ifdef IBLIS_READ
#include "google/protobuf/io/coded_stream_ltcg.h"
#endif
''')

# common.cc's logging, inlined into every GOOGLE_CHECK by LTCG
s=open(I+'stubs/common.h').read().replace('2006001','2006000');orig=s
ca=s.index('class LIBPROTOBUF_EXPORT LogMessage {');cb=s.index('}  // namespace internal',ca);oldcls=s[ca:cb]
ma=s.index('class LIBPROTOBUF_EXPORT Mutex {');mb=s.index('// MutexLock(mu) acquires',ma);oldmu=s[ma:mb]
s=s.replace('  LogMessage(LogLevel level, const char* filename, int line);\n  ~LogMessage();','  LogMessage(LogLevel level, const char* filename, int line)\n    : level_(level), filename_(filename), line_(line) {}\n  ~LogMessage() {}')
s=s.replace('  LogMessage& operator<<(const char* value);','  inline LogMessage& operator<<(const char* value) { message_.append(value, strlen(value)); return *this; }')
s=s.replace('  void operator=(LogMessage& other);','  inline void operator=(LogMessage& other) { other.Finish(); }')
s=re.sub(r'\bstd::string message_','::String_140035890 message_',s).replace('const std::string& value','const ::String_140035890& value')
fin="""
// log_handler_, the silencer's count and the mutex of common.cc
typedef void LogHandlerInternal(LogLevel level, const char* filename, int line, const ::String_140035890& message);
extern LogHandlerInternal* log_handler_;   // 0x0000000141D0CF58
extern int log_silencer_count_;   // 0x0000000141DEAF70
extern Mutex* log_silencer_count_mutex_;   // 0x0000000141F25B98
void InitLogSilencerCountOnce();   // 0x0000000140A6BF50

inline void LogMessage::Finish() {
  bool suppress = false;

  if (level_ != LOGLEVEL_FATAL) {
    InitLogSilencerCountOnce();
    MutexLock lock(log_silencer_count_mutex_);
    suppress = log_silencer_count_ > 0;
  }

  if (!suppress) {
    log_handler_(level_, filename_, line_, message_);
  }

  if (level_ == LOGLEVEL_FATAL) {
    abort();
  }
}

"""
i=s.index('}  // namespace internal',s.index('class LIBPROTOBUF_EXPORT MutexLockMaybe'));fin='#ifdef IBLIS_GENERATED\n'+fin.lstrip('\n').rstrip('\n')+'\n#endif  // IBLIS_GENERATED\n\n'
s=s[:i]+fin.lstrip('\n')+s[i:]
s=s.replace('  void Lock();','  void Lock() { EnterCriticalSection(mInternal); }',1).replace('  void Unlock();','  void Unlock() { LeaveCriticalSection(mInternal); }',1).replace('  struct Internal;\n  Internal* mInternal;','  struct _RTL_CRITICAL_SECTION* mInternal;')
s=s.replace('namespace std {}','struct _RTL_CRITICAL_SECTION;\nextern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(struct _RTL_CRITICAL_SECTION* lpCriticalSection);\nextern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct _RTL_CRITICAL_SECTION* lpCriticalSection);\n\nnamespace std {}',1)
s=s.replace('  struct _RTL_CRITICAL_SECTION* mInternal;','  ::_RTL_CRITICAL_SECTION* mInternal;')
ca=s.index('class LIBPROTOBUF_EXPORT LogMessage {');cb=s.index('}  // namespace internal',ca)
s=s[:ca]+'#ifndef IBLIS_GENERATED\n'+oldcls+'#else   // common.cc\'s bodies, which LTCG inlined into every GOOGLE_CHECK of a generated file\n'+s[ca:cb]+'#endif\n\n'+s[cb:]
ma=s.index('class LIBPROTOBUF_EXPORT Mutex {');mb=s.index('// MutexLock(mu) acquires',ma)
s=s[:ma]+'#ifndef IBLIS_GENERATED\n'+oldmu+'#else\n'+s[ma:mb]+'#endif\n\n'+s[mb:]
open(O+'stubs/common.h','w').write(s)
b=open(B+'base/Source/Include/D2R/BlzString.h').read()
b=b.replace('#pragma once\n','#pragma once\n#include <string.h>\n',1)
b=b.replace('    void clear();\n','#ifdef IBLIS_GENERATED\n    void clear() { pData[0] = 0; nSize = 0; }\n#else\n    void clear();\n#endif\n')
b=b.replace('    String_140035890& assign(const char* pText, unsigned long long nLength);','    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x000000014005CDA0\n    String_140035890& assign(const char* pText) { return assign(pText, strlen(pText)); }\n    String_140035890& assign(const String_140035890& t) { return *this = t; }\n    String_140035890& append(const char* pText, unsigned long long nLength);   // 0x000000014005F130\n    String_140035890(const char* pText) { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000Full; *pData = 0; assign(pText, strlen(pText)); }\n    String_140035890(const char* pText, unsigned long long nLength) { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000Full; *pData = 0; assign(pText, nLength); }\n    ~String_140035890() { if ((long long)nCapacity >= 0) { char* pText = pData; D2_GetAllocator()->Free(pText); } }')
b=b.replace('struct String_140035890\n','IAllocator* D2_GetAllocator();   // 0x0000000140BB4BD0\n\nstruct String_140035890\n',1)
open(B+'ov/D2R/BlzString.h','w').write(b)
shutil.copy(B+'base/Source/Include/D2R/Allocator.h',B+'ov/D2R/Allocator.h')
s=open(O+'message.h').read()
s=s.replace('#ifndef GOOGLE_PROTOBUF_MESSAGE_H__','#ifndef GOOGLE_PROTOBUF_NO_RTTI\n#define GOOGLE_PROTOBUF_NO_RTTI   // Blizzard builds without RTTI\n#endif\n#ifndef GOOGLE_PROTOBUF_MESSAGE_H__',1)
open(O+'message.h','w').write(s)
s=open(O+'unknown_field_set.h').read()
s=s.replace('  UnknownFieldSet();','  UnknownFieldSet() : fields_(NULL) {}')
open(O+'unknown_field_set.h','w').write(s)
s=open(O+'wire_format_lite_inl.h').read()
s=s.replace('inline bool WireFormatLite::ReadMessageNoVirtual(','IBLIS_MSG_READ bool WireFormatLite::ReadMessageNoVirtual(').replace('namespace google {','#ifndef IBLIS_MSG_READ\n#define IBLIS_MSG_READ inline\n#endif\nnamespace google {',1)
assert 'IBLIS_MSG_READ bool' in s
assert 'inline int WireFormatLite::MessageSizeNoVirtual(' in s
s=s.replace('inline int WireFormatLite::MessageSizeNoVirtual(','IBLIS_MSG_SIZE int WireFormatLite::MessageSizeNoVirtual(').replace('namespace google {','#ifndef IBLIS_MSG_SIZE\n#define IBLIS_MSG_SIZE inline\n#endif\nnamespace google {',1)
a='inline uint8* WireFormatLite::WriteMessageNoVirtualToArray(';assert a in s
s=s.replace(a,'IBLIS_MSG_TOARRAY uint8* WireFormatLite::WriteMessageNoVirtualToArray(').replace('namespace google {','#ifndef IBLIS_MSG_TOARRAY\n#define IBLIS_MSG_TOARRAY inline\n#endif\nnamespace google {',1)
open(O+'wire_format_lite_inl.h','w').write(s)
def pad(t,n):
    assert t.count('\n')<=n,(t.count('\n'),n)
    return t+'\n'*(n-t.count('\n'))
shutil.rmtree(B+'pt',1)
for d,_,fs in os.walk(B+'gen1'):
    for f in fs:
        p=os.path.join(d,f);q=B+'pt/'+os.path.relpath(p,B+'gen1');os.makedirs(os.path.dirname(q),exist_ok=True)
        s=fix(open(p).read())
        if f.endswith('.cc'):
            s=re.sub(r'^(void \w+::SharedCtor\(\) \{)',r'IBLIS_SHCTOR \1',s,flags=re.M)
            s=re.sub(r'^(void \w+::SharedDtor\(\) \{)',r'IBLIS_SHDTOR \1',s,flags=re.M)
            s=re.sub(r'^((\w+)::\2\(\)$)',r'IBLIS_CTOR \1',s,flags=re.M)
            s=re.sub(r'^((\w+)::~\2\(\) \{)',r'IBLIS_DTOR \1',s,flags=re.M)
            s=s.replace('inline void protobuf_AssignDescriptorsOnce()','__declspec(noinline) void protobuf_AssignDescriptorsOnce()')
            s=s.replace('// @@protoc_insertion_point(includes)',pad(LT,PAD.get(os.path.relpath(p,B+'gen1')[:-6],11))+'// @@protoc_insertion_point(includes)',1)
        if f.endswith('.pb.h'): s=s.replace('#include <string>\n','#define IBLIS_GENERATED   // D2R: stubs/common.h has its logging inline for generated files, as LTCG saw it\n#include <string>\n',1)
        open(q,'w').write(s)

# pl/: the same files with each default instance file-local, as whole-program optimisation saw it
def local(s,hdr):
    cls=re.findall(r'^  static (\w+)\* default_instance_;$',s,re.M)
    out=[];cur=None;first=True
    for l in s.split('\n'):
        m=re.match(r'^class (\w+) : public ',l)
        if m:
            if first and hdr:
                out+=['IBLIS_DEFAULT(%s) %s_default_instance_;'%(c,c) for c in cls];first=False
            cur=m.group(1)
        m=re.match(r'^(?:inline )?[^\s(#/][^(]*?(\w+)::~?\w+\(',l)
        if m and not l.startswith(' '): cur=m.group(1)
        if re.match(r'^  static \w+\* default_instance_;$',l): continue
        m=re.match(r'^(\w+)\* \1::default_instance_ = NULL;',l)
        if m: out.append('');continue
        l=re.sub(r'((?:::)?(?:\w+::)*)(\w+)::default_instance_\b',r'\1\2_default_instance_',l)
        l=re.sub(r'(?<![\w>.])default_instance_\b',lambda _:cur+'_default_instance_',l)
        l=re.sub(r'\bthis->default_instance_\b',lambda _:cur+'_default_instance_',l)
        l=re.sub(r'^(\s*)((?:\w+::)*\w+_default_instance_) = new (\w+)\(',r'\1*(\3**)&\2 = new \3(',l)
        out.append(l)
    return '\n'.join(out)
shutil.rmtree(B+'pl',1)
for d,_,fs in os.walk(B+'pt'):
    for f in fs:
        p=os.path.join(d,f);q=B+'pl/'+os.path.relpath(p,B+'pt');os.makedirs(os.path.dirname(q),exist_ok=True)
        open(q,'w').write(local(open(p).read(),f.endswith('.h')))
u=open(O+'generated_message_util.h').read()
a='LIBPROTOBUF_EXPORT extern const string* empty_string_;';assert a in u
i=u.index('LIBPROTOBUF_EXPORT inline const string& GetEmptyStringAlreadyInited()')
u=u[:i]+'''// Blizzard's build: a new string from the game's allocator, null if that fails
inline string* NewString() {
  void* memory = GetAllocator()->Allocate(sizeof(string), 16);
  return memory == NULL ? NULL : new (memory) string;
}

'''+u[i:]
u=u.replace(a,'IBLIS_EMPTY_STRING const string* empty_string_;').replace('namespace google {','#ifdef IBLIS_CONST\n#define IBLIS_DEFAULT(T) extern T* const\n#else\n#define IBLIS_DEFAULT(T) static T*\n#endif\n#ifdef IBLIS_LOCAL\n#define IBLIS_EMPTY_STRING static\n#else\n#define IBLIS_EMPTY_STRING extern\n#endif\nnamespace google {',1)
open(O+'generated_message_util.h','w').write(u)

# pm/: pt/ with every accessor that makes a sub-message out of line, to read their addresses (pball.py profile mut)
shutil.rmtree(B+'pm',1)
for d,_,fs in os.walk(B+'pt'):
    for f in fs:
        p=os.path.join(d,f);q=B+'pm/'+os.path.relpath(p,B+'pt');os.makedirs(os.path.dirname(q),exist_ok=True);s=open(p).read()
        if f.endswith('.pb.h'): s=re.sub(r'^inline (::[^\n]*\w+::mutable_\w+\(\) \{)$',r'__declspec(noinline) inline \1',s,flags=re.M)
        open(q,'w').write(s)
# x.ltcg.h: the message helpers retail kept out of line, per message type (addresses from pbharvest.py)
S=json.load(open(B+'sym.json')) if os.path.exists(B+'sym.json') else {}
H={'MessageSizeNoVirtual':'int WireFormatLite::MessageSizeNoVirtual< %s>(const %s& value);',
 'WriteMessageNoVirtualToArray':'uint8* WireFormatLite::WriteMessageNoVirtualToArray< %s>(int field_number_arg, const %s& value, uint8* target);',
 'ReadMessageNoVirtual':'bool WireFormatLite::ReadMessageNoVirtual< %s>(io::CodedInputStream* input_arg, %s* value);'}
spec=[]
for k,v in S.items():
    m=re.match(r'\?\?\$(\w+)@V((?:\w+@)+)@@WireFormatLite@',k)
    if m and m.group(1) in H:
        t='::'+'::'.join([x for x in m.group(2).split('@') if x][::-1]);spec.append((t,m.group(1),v))
json.dump(spec,open(B+'spec.json','w'))
for t in ('pt','pl','pm'):
    for d,_,fs in os.walk(B+t):
        for f in fs:
            if not f.endswith('.pb.cc'): continue
            p=os.path.join(d,f);s=open(p).read()
            used=[x for x in spec if re.search(re.escape(x[0])+r'\b(?!::)',s+open(p[:-2]+'h').read())]
            L=['#pragma once','namespace google {','namespace protobuf {','namespace internal {','']
            for a,h,v in used: L+=['template <>',H[h]%(a,a)+'   // '+v]
            L+=['','}  // namespace internal','}  // namespace protobuf','}  // namespace google','']
            open(p[:-5]+'ltcg.h','w').write('\n'.join(L))
            s=s.replace('#include "google/protobuf/generated_ltcg.h"\n\n','#include "google/protobuf/generated_ltcg.h"\n#include "%s"\n'%(f[:-5]+'ltcg.h'),1);open(p,'w').write(s)

s=open(O+'io/coded_stream.h').read()
s,n=re.subn(r'(  bool ReadLittleEndian64Fallback\(uint64\* value\);)$',r'\1   // 0x0000000140A6C3F0',s,flags=re.M);
s=re.sub(r'(  bool ReadLittleEndian32Fallback\(uint32\* value\);)$',r'\1   // 0x0000000140753F60',s,flags=re.M)
open(O+'io/coded_stream.h','w').write(s)
p=O+'reflection_ops.h';s=open(p).read()
s,n=re.subn(r'(  static void Merge\(const Message& from, Message\* to\);)',r'\1   // 0x0000000140A70290',s);assert n==1
open(p,'w').write(s)

p=O+'repeated_field.h';s=open(p).read()
a='template <typename Element>\nRepeatedPtrField<Element>::~RepeatedPtrField() {';b='template <typename Element>\ninline void RepeatedPtrField<Element>::Clear() {'
assert a in s and b in s
s=s.replace(a,a.replace('\nRep','\nIBLIS_REPEATED_DTOR Rep')).replace(b,b.replace('\ninline','\nIBLIS_REPEATED_CLEAR'))
s=s.replace('namespace google {','''// D2R: whether retail kept these two out of line differs from one element type to the next (generated_ltcg.h)
#ifndef IBLIS_REPEATED_DTOR
#define IBLIS_REPEATED_DTOR
#endif
#ifndef IBLIS_REPEATED_CLEAR
#define IBLIS_REPEATED_CLEAR inline
#endif

namespace google {''',1)
open(p,'w').write(s)

p=O+'wire_format_lite.h';s=open(p).read()
s,n=re.subn(r'(  static inline uint8\* Write(?:String|Bytes)ToArray\(\n[^;]*;)',r'\1   // 0x0000000140713C40',s);assert n==2,n
open(p,'w').write(s)
