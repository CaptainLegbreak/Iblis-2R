import os
exec(open('/home/claude/s/vb12.py').read().split("\nif __name__=='__main__':")[0])
MV=open('/home/claude/iblis-2r/queue/matched/14057CDD0/candidate.cpp').read().split('\n',2)[2].replace('\nObject_000000014057CDD0* sub_000000014057CDD0(','\nstatic __declspec(noinline) Object_000000014057CDD0* sub_000000014057CDD0(')
DC='Object_000000014057CDD0* sub_000000014057CDD0(Object_000000014057CDD0*, Object_000000014057CDD0*);   // 0x000000014057CDD0\n'
A=set(sys.argv[1:])
def e(v,*a,**k):
    if not A or v in A: en(v,*a,**k)
R14='''// A counted object: its count is at 0xC4.
struct Buffer_14063C140 { char _pad00[0xC4]; long nRefs; };
struct BufferRef_14063C140
{
    Buffer_14063C140* p;
    BufferRef_14063C140(const BufferRef_14063C140& t) : p(t.p) { if (p) _InterlockedExchangeAdd(&p->nRefs, 1); }
    ~BufferRef_14063C140();
};
struct Resource_14063C140 { char _pad00[0x28]; short nRefs; };
struct ResourceRef_14063C140
{
    Resource_14063C140* p;
    ResourceRef_14063C140(const ResourceRef_14063C140& t) : p(t.p) { if (p) _InterlockedExchangeAdd16(&p->nRefs, 1); }
    ~ResourceRef_14063C140();
};
'''
Bl=['struct alignas(16) Block { float a[40]; };\n|    Block tBlock;                      // 0x10\n',
'struct alignas(16) BlockA { float a[28]; };\nstruct alignas(16) BlockB { float a[12]; };\n|    BlockA tFirst;                     // 0x10\n    BlockB tSecond;                    // 0x80\n',
'#include <xmmintrin.h>\nstruct Block { __m128 a[10]; };\n|    Block tBlock;                      // 0x10\n',
'#include <xmmintrin.h>\nstruct BlockA { __m128 a[7]; };\nstruct BlockB { __m128 a[3]; };\n|    BlockA tFirst;                     // 0x10\n    BlockB tSecond;                    // 0x80\n',
'struct alignas(16) BlockA { float a[32]; };\nstruct alignas(16) BlockB { float a[8]; };\n|    BlockA tFirst;                     // 0x10\n    BlockB tSecond;                    // 0x90\n',
'struct alignas(16) BlockA { float a[16]; };\nstruct alignas(16) BlockB { float a[24]; };\n|    BlockA tFirst;                     // 0x10\n    BlockB tSecond;                    // 0x50\n']
SR=REFS.replace('    ~SharedRef();\n','    ~SharedRef();\n')
VAR=[b.split('|')[0]+'''struct Record_14063C140
{
    bool bFlag;                        // 0x00
'''+b.split('|')[1]+'''    BufferRef_14063C140 tBuffer;       // 0xB0
    SharedRef tObject;                 // 0xB8
    ResourceRef_14063C140 tResource;   // 0xC8

    Record_14063C140(const Record_14063C140&) = default;
    Record_14063C140(Record_14063C140&& tOther)@1@ { sub_000000014057CDD0(reinterpret_cast<Object_000000014057CDD0*>(this), reinterpret_cast<Object_000000014057CDD0*>(&tOther)); }
    ~Record_14063C140() { sub_000000014057CEA0(reinterpret_cast<Owner*>(this)); }
};
''' for b in Bl]
if __name__=='__main__':
    # the move constructor sets members through the helper, so it must not need default constructors
    D1='struct Owner;\nvoid sub_000000014057CEA0(Owner*);   // 0x000000014057CEA0\n'
    mv=Fn('14057CDD0'); 
    H=SR+R14.replace('    ~BufferRef','    BufferRef_14063C140() {}\n    ~BufferRef').replace('    ~ResourceRef','    ResourceRef_14063C140() {}\n    ~ResourceRef')
    H=H.replace('    SharedRef(const SharedRef& t)','    SharedRef() {}\n    SharedRef(const SharedRef& t)')
    E_='Record_14063C140'
    POST['14063C140']=[('template<> [[noreturn]] void','template<> __forceinline void std::_Destroy_range<std::allocator<%s>>(%s* pFirst, %s* const pLast, std::allocator<%s>& tAllocator)\n{\n    for (; pFirst != pLast; ++pFirst)\n        std::allocator_traits<std::allocator<%s>>::destroy(tAllocator, pFirst);\n}\ntemplate __forceinline void std::vector<%s>::_Destroy(%s*, %s*);\ntemplate<> [[noreturn]] void'%((E_,)*8))]
    H=re.sub(r'    ~\w+Ref\w*\(\);\n','',H)
    e('14063C140','Record_14063C140',H+MV+D1+'@0@',[VAR,['',' noexcept']],Ps=['nnn'],arg='m',umove='inline',copyr='loop',change='inline')
    TB="""struct U64HashTable_1400F9220;
void sub_00000001400F9220(U64HashTable_1400F9220*, unsigned long long);   // 0x00000001400F9220
struct Map_140545710;
void sub_0000000140545710(Map_140545710*);   // 0x0000000140545710
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
inline void* operator new(size_t, void* p, int) { return p; }
struct Node
{
    Node* pNext;                   // 0x00
    unsigned long long nKey;       // 0x08
    SharedRef tValue;              // 0x10
@3@};
// A chained hash table keyed by 64-bit numbers.
struct Table_1405B6700
{
    unsigned long long nBuckets;   // 0x00
    Node** ppBuckets;              // 0x08
    unsigned long long nSize;      // 0x10
    float fMaxLoad;                // 0x18

    Table_1405B6700(const Table_1405B6700& t) : @0@
    {
        sub_00000001400F9220(reinterpret_cast<U64HashTable_1400F9220*>(this), @4@);
        if (t.ppBuckets)
        {
            for (@5@ i = 0; i < nBuckets; ++i)
            {
@1@
            }
        }
    }
    Table_1405B6700(Table_1405B6700&& t) : @2@
    ~Table_1405B6700() { sub_0000000140545710(reinterpret_cast<Map_140545710*>(this)); }
};
"""
    AL='sub_0000000140BB4BD0()->Allocate(sizeof(Node), 16)'
    INI=['nBuckets(t.nBuckets), ppBuckets(nullptr), nSize(t.nSize), fMaxLoad(t.fMaxLoad)']
    import itertools as it
    q=['nBuckets = t.nBuckets;','ppBuckets = nullptr;','nSize = t.nSize;','fMaxLoad = t.fMaxLoad;']
    INI+=['nBuckets(t.nBuckets)\n    {\n        '+' '.join(x)+'\n    //' for x in ()]
    BODY=[' '.join(x) for x in it.permutations(q)]
    TB=TB.replace('Table_1405B6700(const Table_1405B6700& t) : @0@\n    {\n','Table_1405B6700(const Table_1405B6700& t)\n    {\n        @0@\n')
    INI=BODY[2:3]
    CPL=['''                Node** pTo = ppBuckets;
                for (const Node* p = t.ppBuckets[i]; p; p = p->pNext)
                    pTo[i] = ::new (%s) Node{pTo[i], p->nKey, p->tValue};'''%AL,
'''                Node*& pTo = ppBuckets[i];
                for (const Node* p = t.ppBuckets[i]; p; p = p->pNext)
                    pTo = ::new (%s) Node{pTo, p->nKey, p->tValue};'''%AL,
'''                Node** pTo = ppBuckets;
                for (const Node* p = t.ppBuckets[i]; p; p = p->pNext)
                {
                    Node* pNew = ::new (%s) Node{pTo[i], p->nKey, p->tValue};
                    pTo[i] = pNew;
                }'''%AL,
'''                Node** pTo = &ppBuckets[i];
                for (const Node* p = t.ppBuckets[i]; p; p = p->pNext)
                {
                    Node* pNew = ::new (%s) Node{*pTo, p->nKey, p->tValue};
                    *pTo = pNew;
                }'''%AL]
    MVV=['nBuckets(t.nBuckets), ppBuckets(nullptr), nSize(t.nSize), fMaxLoad(t.fMaxLoad)\n    {\n        ppBuckets = t.ppBuckets;\n        t.nSize = 0;\n        t.ppBuckets = nullptr;\n    }',
'nBuckets(t.nBuckets), ppBuckets(nullptr), fMaxLoad(t.fMaxLoad)\n    {\n        nSize = t.nSize;\n        ppBuckets = t.ppBuckets;\n        t.nSize = 0;\n        t.ppBuckets = nullptr;\n    }',
'ppBuckets(nullptr)\n    {\n        nBuckets = t.nBuckets;\n        fMaxLoad = t.fMaxLoad;\n        nSize = t.nSize;\n        ppBuckets = t.ppBuckets;\n        t.nSize = 0;\n        t.ppBuckets = nullptr;\n    }']
    E2='Table_1405B6700'
    POST['1405B6700']=[(a.replace('Record_14063C140',E2),b.replace('Record_14063C140',E2)) for a,b in POST['14063C140']]
    e('1405B6700',E2,re.sub(r'    ~\w+Ref\w*\(\);\n','',REFS)+TB,[INI,CPL,MVV[2:],['','    Node(Node* pNext_, unsigned long long nKey_, const SharedRef& tValue_) : pNext(pNext_), nKey(nKey_), tValue(tValue_) {}\n'],['nBuckets','t.nBuckets'],['unsigned long long']],Ps=['nfn'],arg='m',umove='1405BB6A0',copyr='loop',change='inline')
