exec(open('/home/claude/s/vb8.py').read().split("if __name__")[0])
exec(open('/home/claude/s/vb7.py').read().split("A=set(")[0].split('\n',1)[1])
if __name__=='__main__': A=set(sys.argv[1:])
STR=STR.replace('@0@','            void* pMemory = pData;\n            sub_0000000140B3AC60()->Free(pMemory);\n').replace('    static void Drop(void* p) { sub_0000000140B3AC60()->Free(p); }\n','')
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
    AL='sub_0000000140B3AC60()->Allocate(nCount * sizeof(T), 16)'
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
    return IAL+Fn('140B3AC60').decl().replace('struct IAllocator_415AEB00;\n','')+'''// An array with room for N elements in place; the top bit of the capacity says that it uses that room.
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
        T* const pNew = static_cast<T*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(T), 16));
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
    C=Fn('1405CD620',('void',['void*','Record_1405CD6D0*'])); K=Fn('1405B0B20',('void',['Record_1405CD6D0*','const Record_1405CD6D0*'])); K.name='Item_1404C5340::Item_1404C5340'
    e('1405CD6D0','Record_1405CD6D0','struct Record_1405CD6D0;\n'+C.decl()+K.decl()+'''struct alignas(16) Record_1405CD6D0
{
    void* aData[0x190 / 8];

    Record_1405CD6D0() { %s; }
    Record_1405CD6D0(const Record_1405CD6D0& tOther) { %s; }
    ~Record_1405CD6D0();
};
'''%(C.call('nullptr','this'),K.call('this','&tOther')),[['']],Ps=['nnn'],arg='n',umove='inline',copyr='loop',change='inline',drange='1404C9CF0')
    e('140689BE0','Element_140686760','''struct Element_140686760
{
    @0@
    @1@
};
''',[['float a[11];','float a[8]; float b[3];','float x[4], y[4], z[3];'],['','Element_140686760() {} Element_140686760(const Element_140686760&) = default;']],Ps=['nnn'],arg='c',eb=1,umove='inline',copyr='loop',change='140686760')
    M=Fn('140172BD0'); Q2=Fn('1404DA380')
    e('14068C410','Element_14068C640','struct IAllocator_415AEB00\n{\n    virtual void Slot0();\n    virtual void Slot1();\n    virtual void Slot2();\n    virtual void Slot3();\n    virtual void Free(void* pMemory);\n};\n'+Fn('140B3AC60').decl()+M.decl()+Q2.decl()+'''struct Name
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
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
struct Vector3 { float x, y, z; };
struct Element_14068C640
{
    Name tName;       // 0x00
    Vector3 tFirst;   // 0x48
    Vector3 tSecond;  // 0x54
};
'''%(M.call('this','&tOther'),Q2.call('this','&tOther')),[['']],Ps=PA,arg='m',umove='14068C640',copyr='loop',change='inline')
    M=Fn('1405C9AC0')
    e('1405CD8F0','Record_1405CE120',M.decl()+arr(LOOP,M.call('this','&tOther'))+'''struct Item { float a[41]; @1@ };
struct Record_1405CE120
{
    bool bFlag;                       // 0x00
    int nFirst;                       // 0x04
    int nSecond;                      // 0x08
    int nThird;                       // 0x0C
    int nFourth;                      // 0x10
    InPlaceArray<Item, 8> tItems;     // 0x18
    Record_1405CE120(const Record_1405CE120&) = default;
    Record_1405CE120(Record_1405CE120&&) = default;
    ~Record_1405CE120();
};
''',[['bool'],['','Item() {} Item(const Item&) = default;'],NO,NO,NO,NO,NO,forms(LP[:2]),['InPlaceArray(const InPlaceArray& tOther)','InPlaceArray(const InPlaceArray& tOther) : InPlaceArray()'],['','nSize = 0; pData = reinterpret_cast<T*>(aBuffer); nCapacity = N; bInPlace = 1;']],Ps=['nnn'],arg='m',umove='1405CE120',copyr='loop',change='inline',drange='1405CCAD0')
    M=Fn('1405343B0'); D5=Fn('140534320'); K=Fn('140596970',('void',['const Item_140596970*','const Item_140596970*','Item_140596970*']))
    e('1405953F0','Element_1405956D0','struct Item_140596970 { void* aData[6]; };\n'+M.decl()+D5.decl()+K.decl()+arr(K.call('pFirst','pLast','pTo')+';',M.call('this','&tOther'))+'''struct Element_1405956D0
{
    InPlaceArray<Item_140596970, 8> tItems;   // 0x000
    void* pValue;                             // 0x198
    Element_1405956D0(const Element_1405956D0&) = default;
    Element_1405956D0(Element_1405956D0&&) = default;
    ~Element_1405956D0() { %s; }
};
'''%D5.call('this'),[NO]*7+[forms(['            '+K.call('pFirst','pLast','pTo')+';\n']),['InPlaceArray(const InPlaceArray& tOther)','InPlaceArray(const InPlaceArray& tOther) : InPlaceArray()'],['','nSize = 0; pData = reinterpret_cast<T*>(aBuffer); nCapacity = N; bInPlace = 1;']],Ps=['nnn'],arg='m',umove='1405956D0',copyr='loop',change='inline')
    M=Fn('1405101F0'); D5=Fn('140510160')
    e('1405475C0','Record_14054C9D0',REFS.replace('    ~CountedRef();\n','')+M.decl()+D5.decl()+arr(LOOP,M.call('this','&tOther'),D5.call('this'))+'''extern const void* g_0000000141576E20;   // 0x0000000141576E20
struct Handle
{
    const void* nId;

    Handle(const Handle& t) : nId(t.nId) {}
    Handle(Handle&& t) : nId(t.nId) { t.nId = g_0000000141576E20; }
    ~Handle() { nId = g_0000000141576E20; }
};
struct Item { void* pValue; CountedRef tOwner; };
struct Record_14054C9D0
{
    Handle tHandle;                  // 0x00
    InPlaceArray<Item, 1> tItems;    // 0x08
    Record_14054C9D0(const Record_14054C9D0&) = default;
    Record_14054C9D0(Record_14054C9D0&&) = default;
    ~Record_14054C9D0() {}
};
''',[NO]*7+[forms(LP[:2]),['InPlaceArray(const InPlaceArray& tOther)','InPlaceArray(const InPlaceArray& tOther) : InPlaceArray()'],['','nSize = 0; pData = reinterpret_cast<T*>(aBuffer); nCapacity = N; bInPlace = 1;']],Ps=['nnn'],arg='m',umove='14054C9D0',copyr='loop',change='inline')
