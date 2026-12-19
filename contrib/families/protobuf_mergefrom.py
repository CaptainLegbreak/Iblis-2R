"""Generated protobuf 2.6 generalized MergeFrom wrappers.

Every unit has the same 317-byte body: GOOGLE_CHECK_NE(&from, this) inlined
from stubs/common.h (constructing a LogMessage, appending the CHECK string
through sub_14005F130, then LogFinisher::operator= / LogMessage::Finish,
which are inlined from common.cc), followed by ReflectionOps::Merge.

  python contrib/families/protobuf_mergefrom.py scan
  python contrib/families/protobuf_mergefrom.py gen VA
"""
import json, os, re, sys
import capstone
from familylib import image, functions, taken, short, full, BASE

md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)

COND_STR = 0x1417487E8
SIZE = 0x13D
CALLS = (0x14005F130, 0x140A6BF50, 0x140A70290)


def rip_target(i):
    m = re.search(r'rip ([+-]) (0x[0-9a-f]+)', i.op_str)
    if not m:
        return None
    d = int(m.group(2), 16)
    return i.address + i.size + (d if m.group(1) == '+' else -d)


def parse(img, va, ln):
    if ln != SIZE:
        return None
    ins = list(md.disasm(img.read(va - BASE, ln), va))
    if len(ins) != 73:
        return None
    calls = set()
    cond = False
    file_va = None
    file_str = None
    line = None
    for i in ins:
        rt = rip_target(i)
        if i.mnemonic == 'call':
            if i.op_str.startswith('0x'):
                calls.add(int(i.op_str, 16))
            elif rt is not None:
                calls.add(rt)
        if rt is not None:
            if rt == COND_STR:
                cond = True
            if i.mnemonic == 'lea' and i.op_str.startswith('rcx, [rip'):
                try:
                    s = img.cstr(rt - BASE, 200)
                except Exception:
                    s = ''
                if s.endswith('.pb.cc') and s.startswith('D:\\jenkins\\'):
                    file_va = rt
                    file_str = s
        if i.mnemonic == 'mov' and 'dword ptr [rsp + 0x40]' in i.op_str:
            try:
                line = int(i.op_str.split(', ')[-1], 0)
            except Exception:
                pass
    if not set(CALLS) <= calls or not cond or file_str is None or line is None:
        return None
    return file_va, file_str, line


PROTO_CONST = '0x800000000000000full'
TOKENS = {
    'P': 'pData = aBuffer;',
    'S': 'nSize = 0;',
    'Z': '*pData = 0;',
    'V': '*(volatile unsigned long long*)&nCapacity = %s;' % PROTO_CONST,
    'C': 'nCapacity = %s;' % PROTO_CONST,
    'D': '*(unsigned long long*)((char*)&nSize + 8) = %s;' % PROTO_CONST,
}


def proto_block(ctor_tokens, out_of_class=False):
    body = chr(10).join('        ' + TOKENS[t] for t in ctor_tokens)
    dtor = '''
    ~ProtoString_ProtoMerge()
    {
        if ((long long)nCapacity >= 0)
        {
            char* pDataCopy = pData;
            sub_0000000140BB4BD0()->Free(pDataCopy);
        }
    }
};'''
    if not out_of_class:
        ctor = '    ProtoString_ProtoMerge()' + chr(10) + '    {' + chr(10) + body + chr(10) + '    }' + chr(10)
        tail = ''
    else:
        ctor = '    ProtoString_ProtoMerge();' + chr(10)
        tail = chr(10) + 'ProtoString_ProtoMerge::ProtoString_ProtoMerge()' + chr(10) + '{' + chr(10) + body + chr(10) + '}' + chr(10)
    head = '''struct ProtoString_ProtoMerge
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];
'''
    return head + ctor + dtor + tail


LOG_INLINE = '''    LogMessage_ProtoMerge(int nLevel, const char* szFile, int nLine)
        : level_(nLevel), filename_(szFile), line_(nLine)
    {
    }'''

OP_TEMPLATE = '''    template <unsigned int N>
    LogMessage_ProtoMerge& operator<<(const char (&szText)[N])
    {
        sub_000000014005F130((void*)&message_, (void*)szText, (__int64)(N - 1));
        return *this;
    }'''

OP_CPTR = '''    LogMessage_ProtoMerge& operator<<(const char* szText)
    {
        sub_000000014005F130((void*)&message_, (void*)szText, (__int64)33);
        return *this;
    }'''


def gen(va, file_str, line, ctor_tokens='SPVZ', lm_extra='', sched=0, op=0):
    V = full(va)
    M = 'Message_%s' % V
    text = '''// Written by contrib/families/protobuf_mergefrom.py from the disassembly.

struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(noreturn) void __cdecl abort();

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_000000014005F130(void* pOwner, void* pData, __int64 nCount);   // 0x000000014005F130
void sub_0000000140A6BF50();   // 0x0000000140A6BF50

struct ProtobufMessage_ProtoMerge
{
};

void sub_0000000140A70290(const ProtobufMessage_ProtoMerge& from, ProtobufMessage_ProtoMerge* pTo);   // 0x0000000140A70290

extern void* g_0000000141F25B98;   // 0x0000000141F25B98
extern int g_0000000141DEAF70;   // 0x0000000141DEAF70

struct ProtobufMutex_ProtoMerge
{
    CRITICAL_SECTION* pInternal;

    void Lock()
    {
        EnterCriticalSection(pInternal);
    }

    void Unlock()
    {
        LeaveCriticalSection(pInternal);
    }
};

struct ProtobufMutexLock_ProtoMerge
{
    ProtobufMutex_ProtoMerge* pMutex;

    explicit ProtobufMutexLock_ProtoMerge(ProtobufMutex_ProtoMerge* pMutex_)
        : pMutex(pMutex_)
    {
        pMutex->Lock();
    }

    ~ProtobufMutexLock_ProtoMerge()
    {
        pMutex->Unlock();
    }
};

@@PROTO@@

struct LogMessage_ProtoMerge
{
    int level_;
    const char* filename_;
    int line_;
    ProtoString_ProtoMerge message_;

@@LOGMESSAGE_CTOR@@

    ~LogMessage_ProtoMerge()
    {
    }

@@OPERATOR@@

    void Finish();
};

struct LogFinisher_ProtoMerge
{
    void operator=(LogMessage_ProtoMerge& tMessage)
    {
        tMessage.Finish();
    }
};

typedef void ProtobufLogHandler_ProtoMerge(int nLevel, const char* szFile, int nLine,
                                           const ProtoString_ProtoMerge& tMessage);
extern ProtobufLogHandler_ProtoMerge* g_0000000141D0CF58;   // 0x0000000141D0CF58

inline void LogMessage_ProtoMerge::Finish()
{
    bool suppress = false;

    if (level_ != 3)
    {
        sub_0000000140A6BF50();
        ProtobufMutexLock_ProtoMerge lock(reinterpret_cast<ProtobufMutex_ProtoMerge*>(g_0000000141F25B98));
        suppress = g_0000000141DEAF70 > 0;
    }

    if (!suppress)
    {
        g_0000000141D0CF58(level_, filename_, line_, message_);
    }

    if (level_ == 3)
    {
        abort();
    }
}

#define GOOGLE_CHECK_NE(A, B) GOOGLE_CHECK((A) != (B))
#define GOOGLE_CHECK(EXPRESSION) \\
    (EXPRESSION) ? (void)0 : LogFinisher_ProtoMerge() = LogMessage_ProtoMerge(3, __FILE__, __LINE__) << "CHECK failed: " #EXPRESSION ": "

struct %s : ProtobufMessage_ProtoMerge
{
    void MergeFrom(const ProtobufMessage_ProtoMerge& from);
};

// 0x%s
void %s::MergeFrom(const ProtobufMessage_ProtoMerge& from)
{
#line %d %s
    GOOGLE_CHECK_NE(&from, this);
    sub_0000000140A70290(from, this);
}
''' % (M, V, M, line, json.dumps(file_str))
    out_of_class = sched in (1, 5)
    text = text.replace('@@PROTO@@', proto_block(ctor_tokens, out_of_class))
    if op == 1:
        text = text.replace('@@OPERATOR@@', OP_CPTR)
    else:
        text = text.replace('@@OPERATOR@@', OP_TEMPLATE)
    extra = ('' if not lm_extra else chr(10) + '        ' + lm_extra)
    if sched == 0:
        ctor_text = '''    LogMessage_ProtoMerge(int nLevel, const char* szFile, int nLine)
        : level_(nLevel), filename_(szFile), line_(nLine)
    {''' + extra + chr(10) + '    }'
    elif sched in (1, 5):
        ctor_text = '    LogMessage_ProtoMerge(int nLevel, const char* szFile, int nLine);'
        defn = '''LogMessage_ProtoMerge::LogMessage_ProtoMerge(int nLevel, const char* szFile, int nLine)
    : level_(nLevel), filename_(szFile), line_(nLine)
{''' + extra + chr(10) + '}' + chr(10) + chr(10) + 'inline void LogMessage_ProtoMerge::Finish()'
        text = text.replace('inline void LogMessage_ProtoMerge::Finish()', defn)
    elif sched == 2:
        ctor_text = '''    LogMessage_ProtoMerge(int nLevel, const char* szFile, int nLine)
    {
        level_ = nLevel;
        filename_ = szFile;
        line_ = nLine;''' + extra + chr(10) + '    }'
    elif sched == 3:
        ctor_text = '''    LogMessage_ProtoMerge(int nLevel, const char* szFile, int nLine)
    {
        level_ = nLevel;
        filename_ = szFile;''' + extra + chr(10) + '''        line_ = nLine;
    }'''
    else:
        ctor_text = '''    LogMessage_ProtoMerge(int nLevel, const char* szFile, int nLine)
    {
        level_ = nLevel;''' + extra + chr(10) + '''        filename_ = szFile;
        line_ = nLine;
    }'''
    text = text.replace('@@LOGMESSAGE_CTOR@@', ctor_text)
    if sched == 4:
        text = text.replace('''#define GOOGLE_CHECK_NE(A, B) GOOGLE_CHECK((A) != (B))
#define GOOGLE_CHECK(EXPRESSION) \\
    (EXPRESSION) ? (void)0 : LogFinisher_ProtoMerge() = LogMessage_ProtoMerge(3, __FILE__, __LINE__) << "CHECK failed: " #EXPRESSION ": "''',
                            '''#define GOOGLE_CHECK_NE(A, B) GOOGLE_CHECK((A) != (B))
#define GOOGLE_CHECK(EXPRESSION) \\
    if (EXPRESSION) {} else LogFinisher_ProtoMerge() = LogMessage_ProtoMerge(3, __FILE__, __LINE__) << "CHECK failed: " #EXPRESSION ": "''')
    return text


DIAG = True
DIAG_VA = 0x14071EA00
CONST = PROTO_CONST
DIAG_TESTS = [
    ('SPVZ', '', 0, 0),
    ('SPVZ', '', 1, 0),
    ('SPVZ', '', 2, 0),
    ('SPVZ', '', 0, 1),
    ('SPZ', 'message_.nCapacity = %s;' % CONST, 0, 0),
    ('PSZ', 'message_.nCapacity = %s;' % CONST, 0, 0),
    ('SPZ', 'message_.nCapacity = %s;' % CONST, 1, 0),
    ('SPZ', 'message_.nCapacity = %s;' % CONST, 2, 0),
    ('SPZ', 'message_.nCapacity = %s;' % CONST, 0, 1),
    ('PSZ', 'message_.nCapacity = %s;' % CONST, 1, 0),
    ('SPDZ', '', 0, 0),
    ('SPCZ', '', 0, 0),
    ('PSVZ', '', 0, 0),
    ('SPVZ', '', 4, 0),
    ('SPZ', 'message_.nCapacity = %s;' % CONST, 3, 0),
    ('SPZ', 'message_.nCapacity = %s;' % CONST, 4, 0),
    ('SPVZ', '', 5, 0),
    ('SPVZ', '', 0, 1),
]


def diag():
    tools = os.path.join(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))), 'tools')
    sys.path.insert(0, tools)
    from common import compile_unit, Obj, markers
    from match import Comparer, Mismatch
    img = image()
    va = DIAG_VA
    ln = next(e[1] for e in functions() if int(e[0], 16) == va)
    file_va, file_str, line = parse(img, va, ln)
    wd = os.path.join(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))), 'work')
    os.makedirs(wd, exist_ok=True)
    md2 = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    for n, (toks, extra, sched, op) in enumerate(DIAG_TESTS):
        src = os.path.join(wd, 'proto_diag_%d.cpp' % n)
        objp = os.path.join(wd, 'proto_diag_%d.obj' % n)
        open(src, 'w').write(gen(va, file_str, line, toks, extra, sched, op))
        ok, out = compile_unit(src, objp)
        sys.stderr.write('DIAG V%d %s/%s/%d/%d compile ok=%s' % (n, toks, extra, sched, op, ok) + chr(10))
        if not ok:
            sys.stderr.write('DIAG V%d %s' % (n, out[-500:]) + chr(10))
            continue
        obj = Obj(objp)
        defs, refs = markers(src)
        c = Comparer(img, obj, defs, refs)
        tsym = [s for s in obj.functions() if 'MergeFrom' in s['name']]
        if not tsym:
            sys.stderr.write('DIAG V%d no function' % n + chr(10))
            continue
        try:
            c.reference(tsym[0], va, 0, 'target')
            sys.stderr.write('DIAG V%d MATCH EQUAL' % n + chr(10))
        except Mismatch as m:
            sys.stderr.write('DIAG V%d MISMATCH %s' % (n, m) + chr(10))
        sec, start, end = obj.extent(tsym[0])
        code = sec['data'][start:end]
        sys.stderr.write('DIAG V%d OURS %d bytes %s' % (n, len(code), code.hex()) + chr(10))
        if len(code) == 0x13D:
            for i in md2.disasm(code, va):
                sys.stderr.write('DIAG V%d %016X %-8s %s' % (n, i.address, i.mnemonic, i.op_str) + chr(10))


if __name__ == '__main__':
    img = image()
    if sys.argv[1:2] == ['scan']:
        if DIAG:
            diag()
            sys.exit(0)
        busy = taken()
        for e in functions():
            v = int(e[0], 16)
            if short(v) in busy:
                continue
            if parse(img, v, e[1]):
                print('0x%X' % v)
    elif sys.argv[1:2] == ['gen']:
        v = int(sys.argv[2], 16)
        ln = next(e[1] for e in functions() if int(e[0], 16) == v)
        r = parse(img, v, ln)
        if not r:
            sys.exit('0x%X is not a protobuf MergeFrom wrapper of the handled shape' % v)
        print(gen(v, r[1], r[2]), end='')
    else:
        sys.exit(__doc__)
