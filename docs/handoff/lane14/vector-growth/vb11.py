exec(open('/home/claude/s/vb9.py').read().split("if __name__=='__main__':\n    C=Fn")[0])
A=set(sys.argv[1:])
SA=Fn('140111C30').decl()+'''struct String_1402A5050
{
    void* aData[0xB8 / 8];

    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
    String_1402A5050(const String_1402A5050& tOther) { %s; }
};
'''%Fn('140111C30').call('this','&tOther')
BEST=["        const T* pFirst = tOther.pData;\n        const T* pLast = pFirst + tOther.nSize;\n        const unsigned long long nCount = pLast - pFirst;\n        if (nCount)\n        {\n            T* pTo = nCount > N ? Grow(nCount) : pData;\n            Copy(pFirst, pLast, pTo);\n            nSize = nCount;\n        }\n","        const T* pFirst = tOther.pData;\n        const T* pLast = pFirst + tOther.nSize;\n        const unsigned long long nCount = pLast - pFirst;\n        if (nCount)\n        {\n            T* pTo = pData;\n            if (nCount > N)\n            {\n                pTo = static_cast<T*>(sub_0000000140BB4BD0()->Allocate(nCount * sizeof(T), 16));\n                pData = pTo;\n                nCapacity = nCount;\n                bInPlace = 0;\n            }\n            Copy(pFirst, pLast, pTo);\n            nSize = nCount;\n        }\n"]
BEST+=[x.replace("        const T* pLast = pFirst + tOther.nSize;\n","        const T* pLast = tOther.pData + tOther.nSize;\n") for x in BEST]+[x.replace("        const T* pFirst = tOther.pData;\n        const T* pLast = pFirst + tOther.nSize;\n","        const InPlaceArray* const& pOther = &tOther;\n        const T* pLast = pOther->pData + pOther->nSize;\n        const T* pFirst = pOther->pData;\n") for x in BEST]
D3=[['InPlaceArray(const InPlaceArray& tOther) : InPlaceArray()'],['']]
def cm(E): return '    %s(const %s&) = default;\n    %s(%s&&) = default;\n'%(E,E,E,E)
if __name__=='__main__':
    e('140838900','Element_140835900',REFS.replace('    ~CountedRef();\n','')+'''struct Element_140835900
{
    @0@
    bool bFirst;          // 0x14
    bool bSecond;         // 0x15
    CountedRef tOwner;    // 0x18
};
''',[['struct Block { float a[4]; } tBlock; int nValue;','struct Block { float a[5]; } tBlock;','struct Block { void* a; void* b; } tBlock; int nValue;']],Ps=['nnn'],arg='m',umove='inline',copyr='loop',change='140835900')
    e('140838B00','Record_140838B00',SA+'''struct Inner_14051EDB0
{
    void* aData[0x58 / 8];

    Inner_14051EDB0(Inner_14051EDB0&& tOther);   // 0x000000014051EDB0
};
struct Vector3 { float x, y, z; };
struct Record_140838B00
{
    String_1402A5050 tPath;    // 0x000
    Inner_14051EDB0 tName;     // 0x0B8
    Vector3 tValue;            // 0x110
    int nValue;                // 0x11C
    bool bValue;               // 0x120
    Record_140838B00(const Record_140838B00&);
    Record_140838B00(Record_140838B00&&) = default;
};
''',[['']],Ps=['nnn','ntn','nnt','ntt'],arg='m',eb=1,umove='140839CB0',copyr='140839C00',change='140839B70')
    e('140838E80','Record_14083A120',SA+'''struct Record_14083A120
{
    String_1402A5050 tPath;    // 0x00
    int nFirst;                // 0xB8
    int nSecond;               // 0xBC
    int nThird;                // 0xC0
    bool bFirst;               // 0xC4
    bool bSecond;              // 0xC5
    bool bThird;               // 0xC6
};
''',[['']],Ps=['nnn','ntn','nnt','ntt'],arg='m',eb=1,umove='14083A120',copyr='14083A080',change='140839FC0')
    D5=Fn('140539A60')
    e('140839630','Record_140839D60',REFS.replace('    ~SharedRef();\n','')+SA+D5.decl()+'''struct Record_140839D60
{
    String_1402A5050 tPath;    // 0x00
    SharedRef tObject;         // 0xB8
%s    ~Record_140839D60() { %s; }
};
'''%(cm('Record_140839D60'),D5.call('this')),[['']],Ps=PA,arg='m',umove='140839D60',copyr='loop',change='inline')
    e('140839870','Item_14083A1C0',SA+'''struct Item_14083A1C0
{
    int nValue;                // 0x00
    String_1402A5050 tPath;    // 0x08
%s    ~Item_14083A1C0();
};
'''%cm('Item_14083A1C0'),[['']],Ps=PA,arg='m',umove='14083A1C0',copyr='loop',change='inline',drange='140834E10')
    M=Fn('14057EA60'); D5=Fn('14057E370')
    e('14083A6C0','SmallArray_14083B080',REFS.replace('    ~CountedRef();\n','')+M.decl()+D5.decl()+arr('',M.call('this','&tOther'))+'''struct SmallArray_14083B080
{
    InPlaceArray<CountedRef, 16> tItems;   // 0x00
%s    ~SmallArray_14083B080() { %s; }
};
'''%(cm('SmallArray_14083B080'),D5.call('this')),[NO]*7+[BEST]+D3,Ps=['nnn'],arg='m',umove='14083B080',copyr='loop',change='inline')
