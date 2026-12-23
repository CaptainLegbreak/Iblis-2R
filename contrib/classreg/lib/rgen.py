import sys; pass
HEAD0='''typedef void* (*Alloc_141DE7268)(unsigned long long nSize, unsigned long long nAlignment, int nFlags);
extern Alloc_141DE7268 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlignment, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called, since it stands in for the hook

// The allocation hook when one is installed, the default allocator otherwise.
inline void* AllocateObject(unsigned long long nSize, unsigned long long nAlignment, int nFlags = 0)
{
    return g_0000000141DE7268 ? g_0000000141DE7268(nSize, nAlignment, nFlags) : sub_00000001407E2F70(nSize, nAlignment, nFlags);
}
inline void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }

struct MemberInfo;

// Describes one reflected class: its name, category, size and list of members.
struct ClassInfo
{
    const char* szName;                 // 0x00
    const char* szCategory;             // 0x08
    long long n10;                      // 0x10
    int nSize;                          // 0x18
    int n1C;                            // 0x1C
    void* p20;                          // 0x20
    void* p28;                          // 0x28
    void* p30;                          // 0x30
    void* p38;                          // 0x38

    ClassInfo() : szCategory("General"), n10(-1), n1C(0), p20(0), p28(0), p30(0), p38(0) {}

    void AddMember(MemberInfo* pMember);   // 0x00000001407ECDB0
    void Finish(void* pObject);   // 0x00000001407ECE20
};

inline ClassInfo* NewClassInfo()
{
    void* pMemory = AllocateObject(sizeof(ClassInfo), 8);
    return pMemory ? new (pMemory) ClassInfo() : 0;
}

extern const char g_00000001417320E0[];   // 0x00000001417320E0

%(EED)s// An index that starts out as none.
struct Guid
{
    int nValue;                         // 0x00
    Guid() {}
    explicit Guid(int nValueIn) : nValue(nValueIn) {}
};

%(KS)s// One reflected member. Its fluent operators add the next member to the same class and return it.
struct MemberInfo
{
    const void* pVtbl;                  // 0x00
    %(KT)s
    void* pValue;                       // 0x10
    void* pTraits;                      // 0x18
    ClassInfo* pClass;                  // 0x20
    Guid tIndex;                        // 0x28
    const char* szName;                 // 0x30
    const char* szCategory;             // 0x38

    __forceinline MemberInfo(%(KA)s, ClassInfo* pClassIn, const char* szNameIn, void* pValueIn, void* pTraitsIn)
        : pVtbl(g_00000001417320E0), %(KI)s, pValue(pValueIn), pTraits(pTraitsIn), pClass(pClassIn), tIndex(-1),
          szName(szNameIn), szCategory(pClassIn ? pClassIn->szCategory : 0)
    {
    }

%(APL)s%(DECL)s    template <class T>
    __forceinline MemberInfo* Add(const char* szName, void* pValue)
    {
        void* pMemory = AllocateObject(sizeof(T), 8);
        MemberInfo* pMember = pMemory ? new (pMemory) T(pClass, szName, pValue) : 0;
        pClass->AddMember(pMember);
        return pMember;
    }
};

'''
KV={'plain':dict(KA='int nKindIn',KI='nKind(nKindIn)',KT='int nKind;                          // 0x08',KS='')}
KV['st']=dict(KA='int nKindIn, bool bList',KI='tKind(nKindIn, bList)',KT='Kind tKind;                          // 0x08',KS='''// A member's kind; the top bit marks a list.
struct Kind
{
    unsigned int nValue;                // 0x00
    Kind(int nKind, bool bList) : nValue(nKind) { if (bList) nValue |= 0x80000000; }
};

''')
KV['st2']=dict(KV['st'],KS=KV['st']['KS'].replace(' : nValue(nKind) { if (bList) nValue |= 0x80000000; }',' : nValue(bList ? nKind | 0x80000000 : nKind) {}'))
KV['st3']=dict(KV['st'],KS=KV['st']['KS'].replace(' : nValue(nKind) { if (bList) nValue |= 0x80000000; }',' { if (bList) nValue = nKind | 0x80000000; else nValue = nKind; }'))
import os
KN=os.environ.get('KN','plain')
EEDB=open(__import__('os').path.abspath(__file__).rsplit('/contrib/',1)[0]+'/queue/matched/1407EED70/candidate.cpp').read().replace('// 0x00000001407EED70\nvoid sub','// 0x00000001407EED70\nstatic __declspec(noinline) void sub').rstrip()+'\n\n'
APL='''    // Joins the settings with the member's own.
    MemberInfo* Apply(const struct Settings& tSettings)
    {
        sub_00000001407EED70((Settings_1407EED70*)((char*)this + 0x40), (const Settings_1407EED70*)&tSettings);
        return this;
    }

'''
ACT='''    // The same for a member that follows another.
    __forceinline MemberInfo(int nKindIn, bool bList, ClassInfo* pClassIn, const char* szNameIn, void* pValueIn, void* pTraitsIn)
    {
        pVtbl = g_00000001417320E0;
        pValue = pValueIn;
        SetKind(nKindIn, bList);
        szName = szNameIn;
        pTraits = pTraitsIn;
        pClass = pClassIn;
        tIndex.nValue = -1;
        szCategory = pClassIn ? pClassIn->szCategory : 0;
    }

    void SetKind(int nKindIn, bool bList)
    {
        if (bList)
            nKind = nKindIn | 0x80000000;
        else
            nKind = nKindIn;
    }

'''
class _H:
    def __mod__(self,d):
        x=dict(KV[KN],EED='',APL='')
        if d.get('S',1): x['EED']=EEDB; x['APL']=APL
        if d.get('A'): x['APL']=ACT+x['APL']
        x.update(d); return HEAD0%x
HEAD=_H()
FIRST='''// Adds a class's first member.
template <class T>
__forceinline MemberInfo* AddFirst(ClassInfo* pClass, const char* szName, void* pValue)
{
    void* pMemory = AllocateObject(sizeof(T), 8);
    MemberInfo* pMember = pMemory ? new (pMemory) T(pClass, szName, pValue) : 0;
    pClass->AddMember(pMember);
    return pMember;
}

'''
TR='''    int n00;                            // 0x00
    Callback tCallback08;               // 0x08
    Callback tCallback18;               // 0x18
    Callback tCallback28;               // 0x28
    Callback tCallback38;               // 0x38
    void* p48;                          // 0x48
    int n50;                            // 0x50
    void* p58;                          // 0x58
    Storage* pStorage;                  // 0x60
'''
INI='n00(0), p48(0), n50(0), p58(0), pStorage(&tStorage)'
STO='''struct Callback
{
    void* pObject;                      // 0x00
    void* pfnCall;                      // 0x08
    Callback() : pObject(0), pfnCall(0) {}
};

// How many elements a list holds and how many fit.
struct ListSizes
{
    unsigned int nCount;                // 0x00
    unsigned int nCapacity;             // 0x04
    ListSizes() : nCount(0), nCapacity(0) {}
};

struct Storage
{
    void* pData;                        // 0x00
    ListSizes tSizes;                   // 0x08
    __forceinline Storage() : pData(0) {}
};

'''
SLOT='''struct Slot
{
    long long nValue;                   // 0x00
    Slot();   // 0x00000001407E3970
};

'''
SLOT_='''void* sub_00000001407E3970(void* pValue); // 0x00000001407E3970
// iblis: differs called as a plain function on the raw slot; its definition is a constructor, which returns its object

struct Slot
{
    void* pValue;                       // 0x00
    Slot() { sub_00000001407E3970(this); }
};

'''
TRA={
'C8':'''// A member's settings when its value is a plain number.
struct Traits78
{
%s    char aUnk68[0x10];                  // 0x68
    Storage tStorage;                   // 0x78

    __forceinline Traits78() : %s {}
};

'''%(TR,INI),
'D0':'''// A member's settings when it keeps two strings.
struct Traits80
{
%s    Slot aSlots[2];                     // 0x68
    void* p78;                          // 0x78
    Storage tStorage;                   // 0x80

    __forceinline Traits80() : %s, p78(0) {}
};

'''%(TR,INI),
'D8':'''// A member's settings when it holds a list.
struct Traits88
{
%s    Slot aSlots[2];                     // 0x68
    Storage tList;                      // 0x78
    Storage tStorage;                   // 0x88

    __forceinline Traits88() : %s {}
};

'''%(TR,INI)}
for _s,_n,_z,_c in(('E0','TraitsA0','0x50',0x140F07F10),('E8','TraitsA8','0x58',0x140F5D2B0)):
    TRA[_s]='''// A member's settings when its value is %s numbers.
struct %s
{
    char aUnk00[0x48];                  // 0x00
    const void* p48;                    // 0x48
    char aUnk50[%s];                  // 0x50

    %s();   // 0x%016X
};

'''%('three' if _s=='E0' else 'four',_n,_z,_n,_c)
def node(name,size,kind,vt,extra,ty=None,follow=0):
    t=ty or {'C8':'Traits78','D0':'Traits80','D8':'Traits88','E0':'TraitsA0','E8':'TraitsA8'}[size]
    d='extern const char g_%016X[];   // 0x%016X\n'%(vt,vt)
    if extra: d+='extern long long g_%016X;   // 0x%016X\n'%(extra,extra)
    return d+'''struct %s : MemberInfo
{
    %s tTraits;                    // 0x40

    %s(ClassInfo* pClass, const char* szName, void* pValue)
        : MemberInfo(%s, pClass, szName, pValue, &tTraits)
    {
        pVtbl = g_%016X;
        tTraits.p48 = %s;
    }
};

'''%(name,t,name,kind,vt,'g_%016X'%extra if extra else '0')
def body(va,cname,size,cat,stmts,w=0):
    r=body_(va,cname,size,cat,stmts)
    if w:
        r=r.replace('ClassInfo* pClass = NewClassInfo();','Holder<ClassInfo*> tClass = { NewClassInfo() };').replace('pClass->','tClass.v->').replace('(pClass, "','(tClass.v, "').replace('return pClass;','return tClass.v;')
        r='template <class T>\nstruct Holder\n{\n    T v;\n};\n\n'+r
    return r
def body_(va,cname,size,cat,stmts):
    s='''// Registers the class with its reflected members.
// 0x%016X
ClassInfo* sub_%016X(char* pObject)
{
    ClassInfo* pClass = NewClassInfo();
    pClass->szName = "%s";
    pClass->nSize = 0x%X;
'''%(va,va,cname,size)
    if cat: s+='    pClass->szCategory = "%s";\n'%cat
    return s+''.join('    %s\n'%x for x in stmts)+'    pClass->Finish(pObject);\n    return pClass;\n}\n'
def wr(va,s):
    import os
    d=__import__('os').path.abspath(__file__).rsplit('/contrib/',1)[0]+'/work/%X'%va; os.makedirs(d,exist_ok=True); open(d+'/candidate.cpp','w').write(s)
def decl(n): return '    MemberInfo* sub_%016X(const char* szName, void* pValue);   // 0x%016X\n'%(n,n)
def node(name,size,kind,vt,extra,ty=None,follow=0):
    t=ty or {'C8':'Traits78','D0':'Traits80','D8':'Traits88','E0':'TraitsA0','E8':'TraitsA8'}[size]
    d='extern const char g_%016X[];   // 0x%016X\n'%(vt,vt)
    if extra: d+='extern long long g_%016X;   // 0x%016X\n'%(extra,extra)
    return d+'''// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct %(n)sBase : MemberInfo
{
    __forceinline %(n)sBase(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo(%(k)s, pClass, szName, pValue, pTraits)
    {
        pVtbl = g_%(v)016X;
    }
};

struct %(n)s : %(n)sBase
{
    %(t)s tTraits;                    // 0x40

    __forceinline %(n)s(ClassInfo* pClass, const char* szName, void* pValue)
        : %(n)sBase(pClass, szName, pValue, &tTraits)
    {
        tTraits.p48 = %(e)s;
    }
};

'''%dict(n=name,t=t,k=kind if KN!='plain' or follow else (kind.split(',')[0] if 'false' in kind else '(int)0x800000%02X'%int(kind.split(',')[0],0)),v=vt,e='&g_%016X'%extra if extra else '0')
OUT={'IntMember':('0xA0',0x1407EA550,'aUnk28'),'StringMember':('0xA8',0x1407EA4E0,'')}
def ext(n):
    z,a,_=OUT[n]
    # full size C8/D0, base is 0x40
    z='0x%X'%(int(z,16)-0x18)
    return '''struct %s : MemberInfo
{
    char aUnk40[%s];                  // 0x40

    %s(ClassInfo* pClass, const char* szName, void* pValue);   // 0x%016X
};

'''%(n,z,n,a)
SET='''struct Handler
{
    void* pObject;                      // 0x00
    void* pfnCall;                      // 0x08
};

// What a member's editor shows and does: flags, four handlers, a kind and a caption. Not original: the empty handlers are
// cleared with SSE stores, from the zeros the original used.
struct Settings
{
    unsigned int nFlags;                // 0x00
    Handler tHandler08;                 // 0x08
    Handler tHandler18;                 // 0x18
    Handler tHandler28;                 // 0x28
    Handler tHandler38;                 // 0x38
    void* p48;                          // 0x48
    int n50;                            // 0x50
    const char* szCaption;              // 0x58
    void* p60;                          // 0x60

%(C)s};

'''
def zr(l,ind='        '): return ''.join(ind+'const __m128i tNone%s = {};\n'%x+ind+'_mm_storeu_si128((__m128i*)&%s, tNone%s);\n'%('tHandler'+x if x!='58' else 'szCaption',x) for x in l)
SC={'none':'    Settings() : nFlags(0), p48(0), n50(0)\n    {\n'+zr(['08','18','28','38','58'])+'    }\n',
'cap':'    explicit Settings(const char* szCaptionIn) : nFlags(0), p48(0), n50(0), szCaption(szCaptionIn), p60(0)\n    {\n'+zr(['08','18','28','38'])+'    }\n',
'kind':'    static Settings Kind(int n)\n    {\n        Settings tResult;\n        tResult.n50 = n;\n        tResult.nFlags = 8;\n        return tResult;\n    }\n'}
def SETB(*k): return SET%{'C':''.join(SC[x]+'\n' for x in k)}
INC='#include <emmintrin.h>\n'
V3264='void* sub_00000001403264A0(void* pValue);   // 0x00000001403264A0\n'
H8='''struct Handler
{
    void* pObject;                      // 0x00
    void* pfnCall;                      // 0x08
    void Set(void* p, void* pfn) { pfnCall = pfn; pObject = pfn ? p : 0; }
};
'''
SET=SET.replace(SET[SET.index('struct Handler\n'):SET.index('// What a member')],H8+'\n')
SC['on']='''    // Tells pfnCall of the changes; the object it is called on is none.
    explicit Settings(void* pfnCall) : nFlags(0), p48(0), n50(0)
    {
        const __m128i tNone18 = {};
        _mm_storeu_si128((__m128i*)&tHandler18, tNone18);
        const __m128i tNone28 = {};
        _mm_storeu_si128((__m128i*)&tHandler28, tNone28);
        const __m128i tNone38 = {};
        _mm_storeu_si128((__m128i*)&tHandler38, tNone38);
        _mm_storeu_si128((__m128i*)&szCaption, tNone38);
        tHandler08.Set(sub_00000001403264A0(0), pfnCall);
    }
'''
SC['cpy']='''    // The settings of a handler, copied and then joined with others.
    Settings(const Settings& tOther, void* pfnCall, void* pObject) : nFlags(0)
    {
        tHandler08.Set(pObject, pfnCall);
        tHandler18.Set(0, 0);
        tHandler28.Set(0, 0);
        tHandler38.Set(0, 0);
        p48 = 0;
        n50 = 0;
        const __m128i tNone58 = {};
        _mm_storeu_si128((__m128i*)&szCaption, tNone58);
        sub_00000001407EED70((Settings_1407EED70*)this, (const Settings_1407EED70*)&tOther);
    }
'''
SK='''    void SetKind(int nKindIn, bool bList)
    {
        if (bList)
            nKind = nKindIn | 0x80000000;
        else
            nKind = nKindIn;
    }

'''
def tor(s):
    if SK not in s: return s
    for x,y in [('    int nKind;                          // 0x08\n','    Kind tKind;                         // 0x08\n'),(SK,''),('SetKind(nKindIn, bList);','tKind.Set(nKindIn, bList);'),(', nKind(nKindIn), ',', '),('szCategory(pClassIn ? pClassIn->szCategory : 0)\n    {\n','szCategory(pClassIn ? pClassIn->szCategory : 0)\n    {\n        tKind.nValue = nKindIn;\n'),
      ('// One reflected member.','''// A member's kind; the top bit marks a list.
struct Kind
{
    unsigned int nValue;                // 0x00

    void Set(int nKind, bool bList)
    {
        nValue = nKind;
        if (bList)
            nValue |= 0x80000000;
    }
};

// One reflected member.''')]:
        assert x in s,x; s=s.replace(x,y)
    return s
