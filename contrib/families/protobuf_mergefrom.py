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


PROTO_HEAD = '''struct ProtoString_ProtoMerge
{
    char* pData;
    unsigned long long nSize;
    %sunsigned long long nCapacity;
    char aBuffer[16];

%s
    ~ProtoString_ProtoMerge()
    {
        if ((long long)nCapacity >= 0)
        {
            char* pDataCopy = pData;
            sub_0000000140BB4BD0()->Free(pDataCopy);
        }
    }
};'''

PROTO_CONST = '0x800000000000000full'


def proto_block(variant):
    if variant == 0:
        cap = ''
        ctor = '''    ProtoString_ProtoMerge()
        : pData(aBuffer), nSize(0), nCapacity(%s)
    {
        *pData = 0;
    }''' % PROTO_CONST
    elif variant == 1:
        cap = 'volatile '
        ctor = '''    ProtoString_ProtoMerge()
        : pData(aBuffer), nSize(0), nCapacity(%s)
    {
        *pData = 0;
    }''' % PROTO_CONST
    elif variant == 2:
        cap = ''
        ctor = '''    ProtoString_ProtoMerge()
        : pData(aBuffer), nSize(0)
    {
        *pData = 0;
        *(volatile unsigned long long*)&nCapacity = %s;
    }''' % PROTO_CONST
    elif variant == 3:
        cap = ''
        ctor = '''    ProtoString_ProtoMerge()
    {
        pData = aBuffer;
        nSize = 0;
        *(volatile unsigned long long*)&nCapacity = %s;
        *pData = 0;
    }''' % PROTO_CONST
    elif variant == 4:
        cap = ''
        ctor = '''    ProtoString_ProtoMerge()
    {
        pData = aBuffer;
        nSize = 0;
        *pData = 0;
        *(volatile unsigned long long*)&nCapacity = %s;
    }''' % PROTO_CONST
    elif variant == 5:
        cap = 'volatile '
        ctor = '''    ProtoString_ProtoMerge()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = %s;
        *pData = 0;
    }''' % PROTO_CONST
    elif variant == 6:
        cap = ''
        ctor = '''    ProtoString_ProtoMerge()
        : pData(aBuffer), nSize(0)
    {
        *(volatile unsigned long long*)&nCapacity = pData - aBuffer + %s;
        *pData = 0;
    }''' % PROTO_CONST
    else:
        cap = ''
        ctor = '''    ProtoString_ProtoMerge()
        : pData(aBuffer), nSize(0)
    {
        *pData = 0;
        nCapacity = %s;
    }''' % PROTO_CONST
    return PROTO_HEAD % (cap, ctor)


def gen(va, file_str, line, variant=0):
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

    LogMessage_ProtoMerge(int nLevel, const char* szFile, int nLine)
        : level_(nLevel), filename_(szFile), line_(nLine)
    {
    }

    ~LogMessage_ProtoMerge()
    {
    }

    template <unsigned int N>
    LogMessage_ProtoMerge& operator<<(const char (&szText)[N])
    {
        sub_000000014005F130((void*)&message_, (void*)szText, (__int64)(N - 1));
        return *this;
    }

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
    return text.replace('@@PROTO@@', proto_block(variant))


DIAG = True
DIAG_VA = 0x14071EA00
DIAG_VARIANTS = (0, 1, 2, 3, 4, 5, 6, 7)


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
    for variant in DIAG_VARIANTS:
        src = os.path.join(wd, 'proto_diag_%d.cpp' % variant)
        objp = os.path.join(wd, 'proto_diag_%d.obj' % variant)
        open(src, 'w').write(gen(va, file_str, line, variant))
        ok, out = compile_unit(src, objp)
        sys.stderr.write('DIAG V%d compile ok=%s\\n' % (variant, ok))
        if not ok:
            sys.stderr.write('DIAG V%d %s\\n' % (variant, out[-500:]))
            continue
        obj = Obj(objp)
        defs, refs = markers(src)
        c = Comparer(img, obj, defs, refs)
        tsym = [s for s in obj.functions() if 'MergeFrom' in s['name']]
        if not tsym:
            sys.stderr.write('DIAG V%d no function\\n' % variant)
            continue
        try:
            c.reference(tsym[0], va, 0, 'target')
            sys.stderr.write('DIAG V%d MATCH EQUAL\\n' % variant)
        except Mismatch as m:
            sys.stderr.write('DIAG V%d MISMATCH %s\\n' % (variant, m))
        sec, start, end = obj.extent(tsym[0])
        code = sec['data'][start:end]
        sys.stderr.write('DIAG V%d OURS %d bytes %s\\n' % (variant, len(code), code.hex()))
        for i in md2.disasm(code, va):
            sys.stderr.write('DIAG V%d %016X %-8s %s\\n' % (variant, i.address, i.mnemonic, i.op_str))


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
