exec(open('/home/claude/s/vb8.py').read().split("if __name__")[0])
exec(open('/home/claude/s/vb7.py').read().split("A=set(")[0].split('\n',1)[1])
if __name__=='__main__': A=set(sys.argv[1:])
STR=STR.replace('@0@','            void* pMemory = pData;\n            sub_0000000140BB4BD0()->Free(pMemory);\n').replace('    static void Drop(void* p) { sub_0000000140BB4BD0()->Free(p); }\n','')
IAL='''struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
'''
NO=['']
def forms(copy,cp=''):
    """ways to write the copy; copy(first,last,to) gives the statement"""
    H=["        const T* pFirst = tOther.pData;\n        const T* const pLast = %s;\n"%x for x in ['tOther.pData + tOther.nSize','tOther.end()','&tOther.pData[tOther.nSize]','tOther.nSize + tOther.pData','&tOther.nSize[tOther.pData]','(const T*)((const char*)pFirst + tOther.nSize * sizeof(T))','(const T*)((const char*)tOther.pData + sizeof(T) * tOther.nSize)','std::next(tOther.pData, tOther.nSize)','pFirst + (long long)tOther.nSize','(const T*)((unsigned long long)pFirst + tOther.nSize * sizeof(T))']]
    H+=["        const T* pFirst = tOther.begin();\n        const T* const pLast = tOther.end();\n","        const unsigned long long nItems = tOther.nSize;\n        const T* pFirst = tOther.pData;\n        const T* const pLast = pFirst + nItems;\n","        const T* pLast = tOther.pData;\n        const T* pFirst = pLast;\n        pLast += tOther.nSize;\n"]
    N=["        const unsigned long long nCount = pLast - pFirst;\n","        unsigned long long nCount = (unsigned long long)(pLast - pFirst);\n"]
    AL='sub_0000000140BB4BD0()->Allocate(nCount * sizeof(T), 16)'
    S=["            T* pTo = pData;\n            if (nCount > N)\n            {\n                pTo = static_cast<T*>(%s);\n                pData = pTo;\n                nCapacity = nCount;\n                bInPlace = 0;\n            }\n"%AL,
       "            if (nCount > N)\n            {\n                T* const pMemory = static_cast<T*>(%s);\n                pData = pMemory;\n                nCapacity = nCount;\n                bInPlace = 0;\n            }\n            T* pTo = pData;\n"%AL,
       "            if (nCount > N)\n                Set(static_cast<T*>(%s), nCount);\n            T* pTo = pData;\n"%AL,
       "            T* pTo = nCount > N ? Grow(nCount) : pData;\n",
       "            if (nCount > N)\n                Grow(nCount);\n            T* pTo = pData;\n"]
    S=S[:1]+S[3:4]
    r=[]
    for h in H:
        for s in S:
            for c in copy: r.append(h+N[0]+"        if (nCount)\n        {\n"+s+c+"            nSize = nCount;\n        }\n")
    S0=["            T* pTo = pData;\n            if (nCount > N)\n            {\n                pTo = static_cast<T*>(%s);\n                pData = pTo;\n                nCapacity = nCount;\n                bInPlace = 0;\n            }\n"%AL,"            if (nCount > N)\n            {\n                pData = static_cast<T*>(%s);\n                nCapacity = nCount;\n                bInPlace = 0;\n            }\n            T* pTo = pData;\n"%AL,"            if (nCount > N)\n            {\n                T* const pMemory = static_cast<T*>(%s);\n                pData = pMemory;\n                nCapacity = nCount;\n                bInPlace = 0;\n            }\n            T* pTo = pData;\n"%AL,"            T* pTo = nCount > N ? Grow(nCount) : pData;\n"]
    r=[]
    for h in ["        const T* pFirst = tOther.pData;\n        const T* pLast = tOther.pData + tOther.nSize;\n","        const T* pLast = tOther.pData + tOther.nSize;\n        const T* pFirst = tOther.pData;\n","        const InPlaceArray* const& pOther = &tOther;\n        const T* pLast = pOther->pData + pOther->nSize;\n        const T* pFirst = pOther->pData;\n","        const T* const& pData_ = tOther.pData;\n        const T* pLast = pData_ + tOther.nSize;\n        const T* pFirst = pData_;\n","        const InPlaceArray* const& pOther = &tOther;\n        Assign(pOther->begin(), pOther->end());\n        return;\n"]:
      for q in ["        unsigned long long nCount = pLast - pFirst;\n","        const unsigned long long nCount = pLast - pFirst;\n        if (!nCount)\n            return;\n"]:
        for s in S0:
            for c in copy: r.append(h+q+"        if (nCount)\n        {\n"+s+c+"            nSize = nCount;\n        }\n")
    return r
LP=["            for (; pFirst != pLast; ++pFirst, ++pTo)\n                ::new (static_cast<void*>(pTo)) T(*pFirst);\n","            Copy(pFirst, pLast, pTo);\n","            while (pFirst != pLast)\n                ::new (static_cast<void*>(pTo++)) T(*pFirst++);\n","            std::uninitialized_copy(pFirst, pLast, pTo);\n"]
def arr(copy,move,dtor=''):
    """in-place array with a copy constructor; copy/move/dtor are statements over pFirst,pLast,pData / this,&tOther"""
    return IAL+Fn('140BB4BD0').decl().replace('struct IAllocator_415AEB00;\n','')+'''// An array with room for N elements in place; the top bit of the capacity says that it uses that room.
template <class T, unsigned long long N> struct InPlaceArray
{
    T* pData;                            // 0x00
    unsigned long long nSize;            // 0x08
    unsigned long long nCapacity : 63;   // 0x10
    unsigned long long bInPlace : 1;
    alignas(8) char aBuffer[sizeof(T) * N];   // 0x18

    InPlaceArray()
    {
        nSize = 0;
        pData = reinterpret_cast<T*>(aBuffer);
        nCapacity = N;
        bInPlace = 1;
    }
    void Set(T* pNew, unsigned long long nNew)
    {
        pData = pNew;
        nCapacity = nNew;
        bInPlace = 0;
    }
    T* Grow(unsigned long long nNew)
    {
        T* const pNew = static_cast<T*>(sub_0000000140BB4BD0()->Allocate(nNew * sizeof(T), 16));
        pData = pNew;
        nCapacity = nNew;
        bInPlace = 0;
        return pNew;
    }
    const T* begin() const { return pData; }
    const T* end() const { return pData + nSize; }
    void Assign(const T* pFirst, const T* const pLast)
    {
        const unsigned long long nCount = pLast - pFirst;
        if (nCount)
        {
            T* pTo = nCount > N ? Grow(nCount) : pData;
            Copy(pFirst, pLast, pTo);
            nSize = nCount;
        }
    }
    template <class I> void AssignT(I pFirst, I pLast)
    {
        const unsigned long long nCount = pLast - pFirst;
        if (nCount)
        {
            T* pTo = nCount > N ? Grow(nCount) : pData;
            Copy(pFirst, pLast, pTo);
            nSize = nCount;
        }
    }
    struct Span
    {
        const T* p;
        unsigned long long n;
        Span(const T* a, unsigned long long b) : p(a), n(b) {}
        const T* begin() const { return p; }
        const T* end() const { return p + n; }
    };
    struct Range
    {
        const T* f;
        const T* l;
        Range(const T* a, const T* b) : f(a), l(b) {}
    };
    Span View() const { return Span(pData, nSize); }
    void AssignS(Span s) { Assign(s.begin(), s.end()); }
    void AssignSR(const Span& s) { Assign(s.begin(), s.end()); }
    void AssignR(const Range& s) { Assign(s.f, s.l); }
    void AssignV(Range s) { Assign(s.f, s.l); }
    void Append(const T* p, unsigned long long n) { Assign(p, p + n); }
    void AssignN(const T* p, unsigned long long n) { const T* const pLast = p + n; Assign(p, pLast); }
    static void Copy(const T* pFirst, const T* pLast, T* pTo)
    {
        for (; pFirst != pLast; ++pFirst, ++pTo)
            ::new (static_cast<void*>(pTo)) T(*pFirst);
    }
    InPlaceArray(InPlaceArray&& tOther) : InPlaceArray() { %s; }
    @8@
    {
        @9@
@7@    }
%s};
'''%(move,('    ~InPlaceArray() { %s; }\n'%dtor) if dtor else '')
LOOP='''for (; pFirst != pLast; ++pFirst, ++pTo)
                ::new (static_cast<void*>(pTo)) T(*pFirst);'''
if __name__=='__main__':
    C=Fn('14063CF90',('void',['void*','Record_14063D040*'])); K=Fn('140620470',('void',['Record_14063D040*','const Record_14063D040*'])); K.name='Item_140533BE0::Item_140533BE0'
    e('14063D040','Record_14063D040','struct Record_14063D040;\n'+C.decl()+K.decl()+'''struct alignas(16) Record_14063D040
{
    void* aData[0x190 / 8];

    Record_14063D040() { %s; }
    Record_14063D040(const Record_14063D040& tOther) { %s; }
    ~Record_14063D040();
};
'''%(C.call('nullptr','this'),K.call('this','&tOther')),[['']],Ps=['nnn'],arg='n',umove='inline',copyr='loop',change='inline',drange='140538590')
    e('1406F9810','Element_1406F6390','''struct Element_1406F6390
{
    @0@
    @1@
};
''',[['float a[11];','float a[8]; float b[3];','float x[4], y[4], z[3];'],['','Element_1406F6390() {} Element_1406F6390(const Element_1406F6390&) = default;']],Ps=['nnn'],arg='c',eb=1,umove='inline',copyr='loop',change='1406F6390')
    M=Fn('1401B0520'); Q2=Fn('140548BD0')
    e('1406FC040','Element_1406FC270','struct IAllocator_415AEB00\n{\n    virtual void Slot0();\n    virtual void Slot1();\n    virtual void Slot2();\n    virtual void Slot3();\n    virtual void Free(void* pMemory);\n};\n'+Fn('140BB4BD0').decl()+M.decl()+Q2.decl()+'''struct Name
{
    char* pData;                 // 0x00
    unsigned long long nSize;    // 0x08
    long long nCapacity;         // 0x10
    char aBuffer[0x30];          // 0x18

    Name(Name&& tOther) { %s; }
    Name(const Name& tOther) { %s; }
    ~Name()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
struct Vector3 { float x, y, z; };
struct Element_1406FC270
{
    Name tName;       // 0x00
    Vector3 tFirst;   // 0x48
    Vector3 tSecond;  // 0x54
};
'''%(M.call('this','&tOther'),Q2.call('this','&tOther')),[['']],Ps=PA,arg='m',umove='1406FC270',copyr='loop',change='inline')
    M=Fn('140639430')
    e('14063D260','Record_14063DA90',M.decl()+arr(LOOP,M.call('this','&tOther'))+'''struct Item { float a[41]; @1@ };
struct Record_14063DA90
{
    bool bFlag;                       // 0x00
    int nFirst;                       // 0x04
    int nSecond;                      // 0x08
    int nThird;                       // 0x0C
    int nFourth;                      // 0x10
    InPlaceArray<Item, 8> tItems;     // 0x18
    Record_14063DA90(const Record_14063DA90&) = default;
    Record_14063DA90(Record_14063DA90&&) = default;
    ~Record_14063DA90();
};
''',[['bool'],['','Item() {} Item(const Item&) = default;'],NO,NO,NO,NO,NO,forms(LP[:2]),['InPlaceArray(const InPlaceArray& tOther)','InPlaceArray(const InPlaceArray& tOther) : InPlaceArray()'],['','nSize = 0; pData = reinterpret_cast<T*>(aBuffer); nCapacity = N; bInPlace = 1;']],Ps=['nnn'],arg='m',umove='14063DA90',copyr='loop',change='inline',drange='14063C440')
    M=Fn('1405A2CE0'); D5=Fn('1405A2C50'); K=Fn('140605840',('void',['const Item_140605840*','const Item_140605840*','Item_140605840*']))
    e('1406042C0','Element_1406045A0','struct Item_140605840 { void* aData[6]; };\n'+M.decl()+D5.decl()+K.decl()+arr(K.call('pFirst','pLast','pTo')+';',M.call('this','&tOther'))+'''struct Element_1406045A0
{
    InPlaceArray<Item_140605840, 8> tItems;   // 0x000
    void* pValue;                             // 0x198
    Element_1406045A0(const Element_1406045A0&) = default;
    Element_1406045A0(Element_1406045A0&&) = default;
    ~Element_1406045A0() { %s; }
};
'''%D5.call('this'),[NO]*7+[forms(['            '+K.call('pFirst','pLast','pTo')+';\n']),['InPlaceArray(const InPlaceArray& tOther)','InPlaceArray(const InPlaceArray& tOther) : InPlaceArray()'],['','nSize = 0; pData = reinterpret_cast<T*>(aBuffer); nCapacity = N; bInPlace = 1;']],Ps=['nnn'],arg='m',umove='1406045A0',copyr='loop',change='inline')
    M=Fn('14057EC00'); D5=Fn('14057EB70')
    e('1405B6090','Record_1405BB4A0',REFS.replace('    ~CountedRef();\n','')+M.decl()+D5.decl()+arr(LOOP,M.call('this','&tOther'),D5.call('this'))+'''extern const void* g_0000000141658BC0;   // 0x0000000141658BC0
struct Handle
{
    const void* nId;

    Handle(const Handle& t) : nId(t.nId) {}
    Handle(Handle&& t) : nId(t.nId) { t.nId = g_0000000141658BC0; }
    ~Handle() { nId = g_0000000141658BC0; }
};
struct Item { void* pValue; CountedRef tOwner; };
struct Record_1405BB4A0
{
    Handle tHandle;                  // 0x00
    InPlaceArray<Item, 1> tItems;    // 0x08
    Record_1405BB4A0(const Record_1405BB4A0&) = default;
    Record_1405BB4A0(Record_1405BB4A0&&) = default;
    ~Record_1405BB4A0() {}
};
''',[NO]*7+[forms(LP[:2]),['InPlaceArray(const InPlaceArray& tOther)','InPlaceArray(const InPlaceArray& tOther) : InPlaceArray()'],['','nSize = 0; pData = reinterpret_cast<T*>(aBuffer); nCapacity = N; bInPlace = 1;']],Ps=['nnn'],arg='m',umove='1405BB4A0',copyr='loop',change='inline')
