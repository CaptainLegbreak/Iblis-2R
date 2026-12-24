exec(open('/home/claude/s/vb9.py').read().split("if __name__=='__main__':\n    C=Fn")[0])
A=set(sys.argv[1:])
SA=Fn('1400F2880').decl()+'''struct String_14025D300
{
    void* aData[0xB8 / 8];

    String_14025D300(String_14025D300&& other);   // 0x000000014025D300
    String_14025D300(const String_14025D300& tOther) { %s; }
};
'''%Fn('1400F2880').call('this','&tOther')
BEST=["        const T* pFirst = tOther.pData;\n        const T* pLast = pFirst + tOther.nSize;\n        const unsigned long long nCount = pLast - pFirst;\n        if (nCount)\n        {\n            T* pTo = nCount > N ? Grow(nCount) : pData;\n            Copy(pFirst, pLast, pTo);\n            nSize = nCount;\n        }\n","        const T* pFirst = tOther.pData;\n        const T* pLast = pFirst + tOther.nSize;\n        const unsigned long long nCount = pLast - pFirst;\n        if (nCount)\n        {\n            T* pTo = pData;\n            if (nCount > N)\n            {\n                pTo = static_cast<T*>(sub_0000000140B3AC60()->Allocate(nCount * sizeof(T), 16));\n                pData = pTo;\n                nCapacity = nCount;\n                bInPlace = 0;\n            }\n            Copy(pFirst, pLast, pTo);\n            nSize = nCount;\n        }\n"]
BEST+=[x.replace("        const T* pLast = pFirst + tOther.nSize;\n","        const T* pLast = tOther.pData + tOther.nSize;\n") for x in BEST]+[x.replace("        const T* pFirst = tOther.pData;\n        const T* pLast = pFirst + tOther.nSize;\n","        const InPlaceArray* const& pOther = &tOther;\n        const T* pLast = pOther->pData + pOther->nSize;\n        const T* pFirst = pOther->pData;\n") for x in BEST]
D3=[['InPlaceArray(const InPlaceArray& tOther) : InPlaceArray()'],['']]
def cm(E): return '    %s(const %s&) = default;\n    %s(%s&&) = default;\n'%(E,E,E,E)
if __name__=='__main__':
    e('1407C7740','Element_1407C4740',REFS.replace('    ~CountedRef();\n','')+'''struct Element_1407C4740
{
    @0@
    bool bFirst;          // 0x14
    bool bSecond;         // 0x15
    CountedRef tOwner;    // 0x18
};
''',[['struct Block { float a[4]; } tBlock; int nValue;','struct Block { float a[5]; } tBlock;','struct Block { void* a; void* b; } tBlock; int nValue;']],Ps=['nnn'],arg='m',umove='inline',copyr='loop',change='1407C4740')
    e('1407C7940','Record_1407C7940',SA+'''struct Inner_1404B0A80
{
    void* aData[0x58 / 8];

    Inner_1404B0A80(Inner_1404B0A80&& tOther);   // 0x00000001404B0A80
};
struct Vector3 { float x, y, z; };
struct Record_1407C7940
{
    String_14025D300 tPath;    // 0x000
    Inner_1404B0A80 tName;     // 0x0B8
    Vector3 tValue;            // 0x110
    int nValue;                // 0x11C
    bool bValue;               // 0x120
    Record_1407C7940(const Record_1407C7940&);
    Record_1407C7940(Record_1407C7940&&) = default;
};
''',[['']],Ps=['nnn','ntn','nnt','ntt'],arg='m',eb=1,umove='1407C8AF0',copyr='1407C8A40',change='1407C89B0')
    e('1407C7CC0','Record_1407C8F60',SA+'''struct Record_1407C8F60
{
    String_14025D300 tPath;    // 0x00
    int nFirst;                // 0xB8
    int nSecond;               // 0xBC
    int nThird;                // 0xC0
    bool bFirst;               // 0xC4
    bool bSecond;              // 0xC5
    bool bThird;               // 0xC6
};
''',[['']],Ps=['nnn','ntn','nnt','ntt'],arg='m',eb=1,umove='1407C8F60',copyr='1407C8EC0',change='1407C8E00')
    D5=Fn('1404CB1C0')
    e('1407C8470','Record_1407C8BA0',REFS.replace('    ~SharedRef();\n','')+SA+D5.decl()+'''struct Record_1407C8BA0
{
    String_14025D300 tPath;    // 0x00
    SharedRef tObject;         // 0xB8
%s    ~Record_1407C8BA0() { %s; }
};
'''%(cm('Record_1407C8BA0'),D5.call('this')),[['']],Ps=PA,arg='m',umove='1407C8BA0',copyr='loop',change='inline')
    e('1407C86B0','Item_1407C9000',SA+'''struct Item_1407C9000
{
    int nValue;                // 0x00
    String_14025D300 tPath;    // 0x08
%s    ~Item_1407C9000();
};
'''%cm('Item_1407C9000'),[['']],Ps=PA,arg='m',umove='1407C9000',copyr='loop',change='inline',drange='1407C3CD0')
    M=Fn('140510050'); D5=Fn('14050F960')
    e('1407C9500','SmallArray_1407C9EC0',REFS.replace('    ~CountedRef();\n','')+M.decl()+D5.decl()+arr('',M.call('this','&tOther'))+'''struct SmallArray_1407C9EC0
{
    InPlaceArray<CountedRef, 16> tItems;   // 0x00
%s    ~SmallArray_1407C9EC0() { %s; }
};
'''%(cm('SmallArray_1407C9EC0'),D5.call('this')),[NO]*7+[BEST]+D3,Ps=['nnn'],arg='m',umove='1407C9EC0',copyr='loop',change='inline')
