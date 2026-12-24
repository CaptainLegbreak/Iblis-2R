import os
exec(open('/home/claude/s/vb12.py').read().split("\nif __name__=='__main__':")[0])
MV=open('/home/claude/iblis-2r/queue/matched/14050E3C0/candidate.cpp').read().split('\n',2)[2].replace('\nObject_000000014050E3C0* sub_000000014050E3C0(','\nstatic __declspec(noinline) Object_000000014050E3C0* sub_000000014050E3C0(')
DC='Object_000000014050E3C0* sub_000000014050E3C0(Object_000000014050E3C0*, Object_000000014050E3C0*);   // 0x000000014050E3C0\n'
A=set(sys.argv[1:])
def e(v,*a,**k):
    if not A or v in A: en(v,*a,**k)
R14='''// A counted object: its count is at 0xC4.
struct Buffer_1405CC7D0 { char _pad00[0xC4]; long nRefs; };
struct BufferRef_1405CC7D0
{
    Buffer_1405CC7D0* p;
    BufferRef_1405CC7D0(const BufferRef_1405CC7D0& t) : p(t.p) { if (p) _InterlockedExchangeAdd(&p->nRefs, 1); }
    ~BufferRef_1405CC7D0();
};
struct Resource_1405CC7D0 { char _pad00[0x28]; short nRefs; };
struct ResourceRef_1405CC7D0
{
    Resource_1405CC7D0* p;
    ResourceRef_1405CC7D0(const ResourceRef_1405CC7D0& t) : p(t.p) { if (p) _InterlockedExchangeAdd16(&p->nRefs, 1); }
    ~ResourceRef_1405CC7D0();
};
'''
Bl=['struct alignas(16) Block { float a[40]; };\n|    Block tBlock;                      // 0x10\n',
'struct alignas(16) BlockA { float a[28]; };\nstruct alignas(16) BlockB { float a[12]; };\n|    BlockA tFirst;                     // 0x10\n    BlockB tSecond;                    // 0x80\n',
'#include <xmmintrin.h>\nstruct Block { __m128 a[10]; };\n|    Block tBlock;                      // 0x10\n',
'#include <xmmintrin.h>\nstruct BlockA { __m128 a[7]; };\nstruct BlockB { __m128 a[3]; };\n|    BlockA tFirst;                     // 0x10\n    BlockB tSecond;                    // 0x80\n',
'struct alignas(16) BlockA { float a[32]; };\nstruct alignas(16) BlockB { float a[8]; };\n|    BlockA tFirst;                     // 0x10\n    BlockB tSecond;                    // 0x90\n',
'struct alignas(16) BlockA { float a[16]; };\nstruct alignas(16) BlockB { float a[24]; };\n|    BlockA tFirst;                     // 0x10\n    BlockB tSecond;                    // 0x50\n']
SR=REFS.replace('    ~SharedRef();\n','    ~SharedRef();\n')
VAR=[b.split('|')[0]+'''struct Record_1405CC7D0
{
    bool bFlag;                        // 0x00
'''+b.split('|')[1]+'''    BufferRef_1405CC7D0 tBuffer;       // 0xB0
    SharedRef tObject;                 // 0xB8
    ResourceRef_1405CC7D0 tResource;   // 0xC8

    Record_1405CC7D0(const Record_1405CC7D0&) = default;
    Record_1405CC7D0(Record_1405CC7D0&& tOther)@1@ { sub_000000014050E3C0(reinterpret_cast<Object_000000014050E3C0*>(this), reinterpret_cast<Object_000000014050E3C0*>(&tOther)); }
    ~Record_1405CC7D0() { sub_000000014050E490(reinterpret_cast<Owner*>(this)); }
};
''' for b in Bl]
if __name__=='__main__':
    # the move constructor sets members through the helper, so it must not need default constructors
    D1='struct Owner;\nvoid sub_000000014050E490(Owner*);   // 0x000000014050E490\n'
    mv=Fn('14050E3C0'); 
    H=SR+R14.replace('    ~BufferRef','    BufferRef_1405CC7D0() {}\n    ~BufferRef').replace('    ~ResourceRef','    ResourceRef_1405CC7D0() {}\n    ~ResourceRef')
    H=H.replace('    SharedRef(const SharedRef& t)','    SharedRef() {}\n    SharedRef(const SharedRef& t)')
    E_='Record_1405CC7D0'
    POST['1405CC7D0']=[('template<> [[noreturn]] void','template<> __forceinline void std::_Destroy_range<std::allocator<%s>>(%s* pFirst, %s* const pLast, std::allocator<%s>& tAllocator)\n{\n    for (; pFirst != pLast; ++pFirst)\n        std::allocator_traits<std::allocator<%s>>::destroy(tAllocator, pFirst);\n}\ntemplate __forceinline void std::vector<%s>::_Destroy(%s*, %s*);\ntemplate<> [[noreturn]] void'%((E_,)*8))]
    H=re.sub(r'    ~\w+Ref\w*\(\);\n','',H)
    e('1405CC7D0','Record_1405CC7D0',H+MV+D1+'@0@',[VAR,['',' noexcept']],Ps=['nnn'],arg='m',umove='inline',copyr='loop',change='inline')
    TB="""struct U64HashTable_1400DD330;
void sub_00000001400DD330(U64HashTable_1400DD330*, unsigned long long);   // 0x00000001400DD330
struct Map_1404D6EC0;
void sub_00000001404D6EC0(Map_1404D6EC0*);   // 0x00000001404D6EC0
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
inline void* operator new(size_t, void* p, int) { return p; }
struct Node
{
    Node* pNext;                   // 0x00
    unsigned long long nKey;       // 0x08
    SharedRef tValue;              // 0x10
@3@};
// A chained hash table keyed by 64-bit numbers.
struct Table_140547C30
{
    unsigned long long nBuckets;   // 0x00
    Node** ppBuckets;              // 0x08
    unsigned long long nSize;      // 0x10
    float fMaxLoad;                // 0x18

    Table_140547C30(const Table_140547C30& t) : @0@
    {
        sub_00000001400DD330(reinterpret_cast<U64HashTable_1400DD330*>(this), @4@);
        if (t.ppBuckets)
        {
            for (@5@ i = 0; i < nBuckets; ++i)
            {
@1@
            }
        }
    }
    Table_140547C30(Table_140547C30&& t) : @2@
    ~Table_140547C30() { sub_00000001404D6EC0(reinterpret_cast<Map_1404D6EC0*>(this)); }
};
"""
    AL='sub_0000000140B3AC60()->Allocate(sizeof(Node), 16)'
    INI=['nBuckets(t.nBuckets), ppBuckets(nullptr), nSize(t.nSize), fMaxLoad(t.fMaxLoad)']
    import itertools as it
    q=['nBuckets = t.nBuckets;','ppBuckets = nullptr;','nSize = t.nSize;','fMaxLoad = t.fMaxLoad;']
    INI+=['nBuckets(t.nBuckets)\n    {\n        '+' '.join(x)+'\n    //' for x in ()]
    BODY=[' '.join(x) for x in it.permutations(q)]
    TB=TB.replace('Table_140547C30(const Table_140547C30& t) : @0@\n    {\n','Table_140547C30(const Table_140547C30& t)\n    {\n        @0@\n')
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
    E2='Table_140547C30'
    POST['140547C30']=[(a.replace('Record_1405CC7D0',E2),b.replace('Record_1405CC7D0',E2)) for a,b in POST['1405CC7D0']]
    e('140547C30',E2,re.sub(r'    ~\w+Ref\w*\(\);\n','',REFS)+TB,[INI,CPL,MVV[2:],['','    Node(Node* pNext_, unsigned long long nKey_, const SharedRef& tValue_) : pNext(pNext_), nKey(nKey_), tValue(tValue_) {}\n'],['nBuckets','t.nBuckets'],['unsigned long long']],Ps=['nfn'],arg='m',umove='14054CBD0',copyr='loop',change='inline')
