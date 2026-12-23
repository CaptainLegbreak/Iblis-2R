"""1407E4430: insert into the table; pure callees"""
import itertools,re,sys; sys.path.insert(0,'/root/s/tx')
Q='/home/claude/iblis-2r/queue/matched/'
def body(v,mark):
    s=open(Q+v+'/candidate.cpp').read(); return s
B5=body('1407E5650',0); 
def gen():
    import r1,r2
    b5=B5; 
    i=b5.index('// 0x00000001407E5650\n'); b5p=b5[:i]+'// 0x00000001407E5650\n__declspec(noinline) '+b5[i+len('// 0x00000001407E5650\n'):]
    HEAD='''unsigned int sub_00000001407E73C0(const void* key, unsigned int len, unsigned int seed);   // 0x00000001407E73C0
'''
    SH=r1.head('X'); SH=SH[SH.index('typedef void'):]
    SETD=re.search(r'void sub_000000014061D0E0\(SharedRef[^\n]*\n',SH).group(0)
    T='''
struct Entry_X
{
    SharedRef_0000000140614050 tKey;    // 0x00
    double a08[2];                      // 0x08
    double f18;                         // 0x18
    unsigned char nState;               // 0x20
    char pad21[7];
};
struct Index_X
{
    int nIndex;
};
@HLP@
struct Table_X
{
    Entry_X* pSlots;                    // 0x00
    unsigned int nCapacity;             // 0x08
    unsigned int nCount;                // 0x0C

    Index_X sub_00000001407E4430(const Entry_X& tEntry);
};

// Puts an entry into the table unless an equal one is there, and tells where it is.
// 0x00000001407E4430
Index_X Table_X::sub_00000001407E4430(const Entry_X& tEntry)
{
    const unsigned int nMask = nCapacity - 1;
    @HASH@
    unsigned int nProbe = 0;
    while (pSlots[nIndex].nState == 0)
    {
        if (@EQ@)
        {
            Index_X tIndex = { (int)nIndex };
            return tIndex;
        }
        ++nProbe;
        nIndex = (nIndex + nProbe) & nMask;
    }
    @INS@
    ++nCount;
    Index_X tIndex = { (int)nIndex };
    return tIndex;
}
'''
    HLP='''__forceinline const char* Data_X(const Shared_0000000140614050* p)
{
    const char* pText;
    if (p)
    {
        pText = p->aText;
        if (p->nLength < 0)
            pText = *(const char* const*)pText;
    }
    else
        pText = nullptr;
    return pText;
}
__forceinline unsigned int Len_X(const Shared_0000000140614050* p) { return p ? p->nLength & 0x3FFFFFFF : 0; }
struct View_X
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08

    __forceinline View_X(const Shared_0000000140614050* p)
    {
        nLength = Len_X(p);
        pText = Data_X(p);
    }
};
__forceinline unsigned int Hash_X(const View_X& t) { return sub_00000001407E73C0(t.pText, t.nLength, t.nLength); }
'''
    HA=['unsigned int nIndex = Hash_X(tEntry.tKey.pShared) & nMask;','const unsigned int nHash = Hash_X(View_X(tEntry.tKey.pShared));\n    unsigned int nIndex = nHash & nMask;','const unsigned int n = Len_X(tEntry.tKey.pShared);\n    const char* sz = Data_X(tEntry.tKey.pShared);\n    unsigned int nIndex = sub_00000001407E73C0(sz, n, n) & nMask;']
    EQ=['pSlots[nIndex].nState == tEntry.nState && @E(pSlots[nIndex], tEntry)','Same_X(pSlots[nIndex], tEntry)']
    INS=['''Entry_X& tSlot = pSlots[nIndex];
    sub_000000014061D0E0(&tSlot.tKey, tEntry.tKey.pShared);
    tSlot.a08[0] = tEntry.a08[0];
    tSlot.a08[1] = tEntry.a08[1];
    tSlot.f18 = tEntry.f18;
    tSlot.nState = tEntry.nState;''','pSlots[nIndex] = tEntry;']
    OP='''
    __forceinline Entry_X& operator=(const Entry_X& t)
    {
        sub_000000014061D0E0(&tKey, t.tKey.pShared);
        @CP@
        nState = t.nState;
        return *this;
    }
};
struct Index_X'''
    CP=['a08[0] = t.a08[0];\n        a08[1] = t.a08[1];\n        f18 = t.f18;','tRest = t.tRest;']
    for pure,hi,(ei,e),(ii,ins),cp,mk in itertools.product((0,1,2,3),range(3),enumerate(EQ),enumerate(INS),(0,1),(0,1)):
        t=T
        if ii==1: t=t.replace('};\nstruct Index_X',OP.replace('@CP@',CP[cp]),1)
        if cp: t=t.replace('    double a08[2];                      // 0x08\n    double f18;                         // 0x18\n','    struct Rest { double a[3]; } tRest; // 0x08\n').replace('tSlot.a08[0] = tEntry.a08[0];\n','tSlot.tRest = tEntry.tRest;\n') if ii==1 else t
        if cp and ii==0: continue
        call='sub_00000001407E5650((const Text_1407E5650&)tSlot, (const Text_1407E5650&)tOther)'
        hl=HLP+'__forceinline bool Same_X(const Entry_X& tSlot, const Entry_X& tOther) { return tSlot.nState == tOther.nState && %s; }\n'%call
        t=t.replace('@HLP@',hl).replace('@HASH@',HA[hi]).replace('@EQ@',e.replace('@E(pSlots[nIndex], tEntry)','sub_00000001407E5650((const Text_1407E5650&)pSlots[nIndex], (const Text_1407E5650&)tEntry)')).replace('@INS@',ins)
        if mk: t=t.replace('    const unsigned int nMask = nCapacity - 1;\n    '+HA[hi],'    '+HA[hi].replace('& nMask','& (nCapacity - 1)')+'\n    const unsigned int nMask = nCapacity - 1;')
        sh=SH
        if pure&1: sh=sh.replace(SETD,r2.A)
        eq=b5p if pure&2 else 'struct TextBlock_1407E5650;\nstruct Text_1407E5650\n{\n    const TextBlock_1407E5650* pBlock;\n};\nbool sub_00000001407E5650(const Text_1407E5650& tA, const Text_1407E5650& tB);   // 0x00000001407E5650\n'
        s='#include <atomic>\n'+sh+'\n'+eq+HEAD+t
        yield '%d%d%d%d%d%d'%(pure,hi,ei,ii,cp,mk),s.replace('_X','_1407E4430')
