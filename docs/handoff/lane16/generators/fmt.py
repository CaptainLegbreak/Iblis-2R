import sys,re; sys.path.insert(0,'/root/s/eq'); import bind,ovl,itertools
B=open('/root/s/eq/b_1407E6860.cpp').read()
def cut(a,b): i=B.index(a); return B[i:B.index(b,i)]
def head(va,view):
    h=B[:B.index('typedef void* (*Realloc_')]+cut('extern int g_0000000141C48F60','// Characters that need not')
    h=h.replace('extern "C" long _InterlockedExchangeAdd(long volatile*, long);\n#pragma intrinsic(_InterlockedExchangeAdd)\n','').replace('#include <new>\n','').replace('struct String_1407737E0;\n','')
    h=re.sub(r'String_1407737E0\* sub_00000001407737E0.*\n','',h)
    h+='''// Characters that need not end in a zero.
struct TextView_140FFEEA0
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08

    __forceinline TextView_140FFEEA0() : pText(nullptr), nLength(0) {}
    __forceinline TextView_140FFEEA0(const char* p, unsigned int n) : pText(p), nLength(n) {}
'''+view+'};\n'
    h+='SharedRef_00000001405A5060* sub_0000000140773C90(SharedRef_00000001405A5060* pOut, const char* pFormat, ...);   // 0x0000000140773C90\n\n'
    h+=cut('struct SharedPtr_140FFEEA0','// The two pieces of code')
    h+='''// The two pieces of code of a built-in function: one that takes its arguments from the script's streams and calls the other.
struct Binding_140FFEEA0
{
    void* pUnpack;                          // 0x00
    void* pFunction;                        // 0x08
    int nIndex;                             // 0x10

    __forceinline void Set(void* pNewUnpack, void* pNewFunction)
    {
        pUnpack = pNewUnpack;
        pFunction = pNewFunction;
        nIndex = g_0000000141C48F60;
    }
};
'''+cut('struct Table_140776500;','void sub_0000000140845780')+cut('__forceinline bool Link(','// Declares the function')
    return h.replace('_1407E6860','_'+va)
VIEW={
'a':'''    __forceinline TextView_140FFEEA0(const Text_1407E6860& t) : pText(nullptr), nLength(t.Length())
    {
        if (nLength)
            pText = t.Data();
    }
''',
'b':'''    __forceinline TextView_140FFEEA0(const Text_1407E6860& t) : pText(t.Length() ? t.Data() : nullptr), nLength(t.Length()) {}
''',
'c':'''    __forceinline TextView_140FFEEA0(const Text_1407E6860& t)
    {
        const char* p = t.Data();
        const unsigned int n = t.Length();
        pText = n ? p : nullptr;
        nLength = n;
    }
''',
'd':'''    __forceinline TextView_140FFEEA0(const Text_1407E6860& t) : nLength(t.Length()) { pText = nLength ? t.Data() : nullptr; }
''',
'e':'''    static __forceinline const char* Pick(const char* p, unsigned int n) { return n ? p : nullptr; }
    __forceinline TextView_140FFEEA0(const Text_1407E6860& t) : pText(Pick(t.Data(), t.Length())), nLength(t.Length()) {}
''',
'f':'''    __forceinline TextView_140FFEEA0(const char* p, unsigned int n, int) : pText(n ? p : nullptr), nLength(n) {}
    __forceinline TextView_140FFEEA0(const Text_1407E6860& t) : TextView_140FFEEA0(t.Data(), t.Length(), 0) {}
''',
'g':'''    __forceinline TextView_140FFEEA0(const Text_1407E6860& t) : pText(nullptr), nLength(0)
    {
        if (t.tRef.pShared)
        {
            const char* p = t.Data();
            nLength = t.Length();
            pText = nLength ? p : nullptr;
        }
    }
'''}
class V(str): pass
FM='''// A text made from a format and its arguments.
struct Formatted_1407E6860
{
    Text_1407E6860 tText;
    const Text_1407E6860& tMade;

    template<class... Args> __forceinline Formatted_1407E6860(const char* pFormat, Args... args) : tMade(*(const Text_1407E6860*)sub_0000000140773C90((SharedRef_00000001405A5060*)&tText, pFormat, args...)) {}
};
'''
ROW='''// What a function of the scripts is called, and its code with and without the index of the particle.
struct Row_140F5E460
{
    TextView_140FFEEA0 tName;               // 0x00
    void* pIndexed;                         // 0x10
    void* pPlain;                           // 0x18
    void* pIntIndexed;                      // 0x20
    void* pIntPlain;                        // 0x28
};
'''
def link(ind,u1,f1,u2,f2,fmt,name,extra='',mode='tmp',op='&='):
    s='if (nWay)\n    tBinding.Set(@%s@, %s);\nelse\n    tBinding.Set(@%s@, %s);\n'%(u1,f1,u2,f2)
    c='sub_0000000140773C90((SharedRef_00000001405A5060*)&tText, "%s", %s, %sszEnd)'%(fmt,name,extra)
    if mode=='tmp': s+='{\n    Text_VA tText;\n    bLinked &= Link(tScope, TextView_140FFEEA0(*(const Text_VA*)%s), tBinding);\n}\n'%c
    if mode=='tmpb': s+='{\n    Text_VA tText;\n    const bool bNew = Link(tScope, TextView_140FFEEA0(*(const Text_VA*)%s), tBinding);\n    bLinked &= bNew;\n}\n'%c
    if mode=='tmpo': s+='{\n    bool bNew;\n    {\n        Text_VA tText;\n        bNew = Link(tScope, TextView_140FFEEA0(*(const Text_VA*)%s), tBinding);\n    }\n    bLinked &= bNew;\n}\n'%c
    return ''.join(' '*ind+l+'\n' if l else '' for l in s.split('\n'))
