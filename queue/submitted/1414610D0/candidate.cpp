// iblis: std:c++17
extern "C" int memcmp(const void* pA, const void* pB, unsigned long long nSize);
struct Array_A2CEF0;
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
struct String_14007A040
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
    __forceinline void clear() { *pData = 0; nSize = 0; }
};
__forceinline int CompareN(const char* a, const char* b, unsigned long long n) { return n ? memcmp(a, b, n) : 0; }
__forceinline int Compare(const String_14007A040& a, const String_14007A040& b)
{
    const unsigned long long n = b.nSize < a.nSize ? b.nSize : a.nSize;
    // non-original: a loop that never runs and leaves no code; without it two registers of the second search are swapped (six other forms of the
    // comparison were tried)
    for (int nNone = 0; nNone < 0; ++nNone) { }
    const int r = CompareN(a.pData, b.pData, n);
    if (r != 0)
        return r;
    return (int)a.nSize - (int)b.nSize;
}
struct Equal
{
    __forceinline bool operator()(const String_14007A040& a, const String_14007A040& b) const { return Compare(a, b) == 0; }
};
struct Less {};
// The names' pointers, walked as the names themselves.
struct Iterator
{
    String_14007A040** p;

    __forceinline String_14007A040& operator*() const { return **p; }
    __forceinline long long operator-(const Iterator& t) const { return p - t.p; }
    __forceinline Iterator& operator++() { ++p; return *this; }
    __forceinline bool operator!=(const Iterator& t) const { return p != t.p; }
    __forceinline bool operator==(const Iterator& t) const { return p == t.p; }
};
void sub_0000000141462060(Iterator itFirst, Iterator itLast, long long nIdeal, Less tLess);   // 0x0000000141462060
template <class I, class P> __forceinline I AdjacentFind(I itFirst, I itLast, P tEqual)
{
    if (itFirst != itLast)
    {
        I it = itFirst;
        for (++it; it != itLast; ++it)
        {
            if (tEqual(*itFirst, *it))
                return itFirst;
            ++itFirst;
        }
    }
    return itLast;
}
__forceinline void Move(String_14007A040& a, String_14007A040& b) { a.MoveFrom(b); }
template <class I, class P> __forceinline I Unique(I itFirst, I itLast, P tEqual)
{
    itFirst = AdjacentFind(itFirst, itLast, tEqual);
    if (itFirst != itLast)
    {
        I itTo = itFirst;
        for (++itFirst; itFirst != itLast; ++itFirst)
            if (!tEqual(*itTo, *itFirst))
                (*++itTo).MoveFrom(*itFirst);
        return ++itTo;
    }
    return itLast;
}
struct Array_1409EF5D0
{
    void Reserve(int nMinimum);   // 0x00000001409EF5D0
};
struct ProtoString_14132B2C0;
struct RepeatedPtrField_140620C60;
ProtoString_14132B2C0* sub_0000000140620C60(RepeatedPtrField_140620C60* pField);   // 0x0000000140620C60
struct RepeatedPtrField_1406D71E0
{
    void MergeFrom(const RepeatedPtrField_1406D71E0& other);   // 0x00000001406D71E0
};
struct Array_1406D70E0
{
    void* apData[3];
    ~Array_1406D70E0();   // 0x00000001406D70E0
};
// Protobuf's list of texts.
struct Names
{
    String_14007A040** ppElements;              // 0x00
    int nSize;                                  // 0x08
    int nAllocated;                             // 0x0c
    int nTotal;                                 // 0x10

    __forceinline Names() : ppElements(nullptr), nSize(0), nAllocated(0), nTotal(0) {}
    __forceinline Names(Iterator itFirst, const Iterator& itLast) : ppElements(nullptr), nSize(0), nAllocated(0), nTotal(0)
    {
        const int nReserve = (int)(itLast.p - itFirst.p);
        if (nReserve != -1)
            reinterpret_cast<Array_1409EF5D0*>(this)->Reserve(nReserve);
        for (; itFirst != itLast; ++itFirst)
            Add(*itFirst);
    }
    __forceinline ~Names() { reinterpret_cast<Array_1406D70E0*>(this)->~Array_1406D70E0(); }
    __forceinline String_14007A040* Add() { return reinterpret_cast<String_14007A040*>(sub_0000000140620C60(reinterpret_cast<RepeatedPtrField_140620C60*>(this))); }
    __forceinline static void Assign(String_14007A040& tTo, const String_14007A040& t) { reinterpret_cast<String_1400357E0&>(tTo).assign(t.pData, t.nSize); }
    __forceinline void Add(const String_14007A040& t) { Assign(*Add(), t); }
    __forceinline Iterator begin() { return { ppElements }; }
    __forceinline Iterator end() { return { ppElements + nSize }; }
    __forceinline void Clear()
    {
        for (int i = 0; i < nSize; i++)
            ppElements[i]->clear();
        nSize = 0;
    }
    __forceinline void CopyFrom(const Names& t)
    {
        if (this == &t)
            return;
        Clear();
        reinterpret_cast<RepeatedPtrField_1406D71E0*>(this)->MergeFrom(reinterpret_cast<const RepeatedPtrField_1406D71E0&>(t));
    }
};
struct Tags_1412B4450
{
    char a00[0x78];
    Names tNames;                               // 0x78
};
struct Message_1412B4450;
void* sub_00000001412B4450(Message_1412B4450* pThis);   // 0x00000001412B4450
struct Deletable_0000000141482FB0;
extern Deletable_0000000141482FB0* Context_default_instance_;   // 0x0000000141D22130
struct Context_141460F00
{
    char a00[0x30];
    unsigned int aHasBits[1];                   // 0x30
    char a34[0x1c];
    Tags_1412B4450* pTags;                      // 0x50

    __forceinline bool has_tags() const { return (aHasBits[0] >> 3) & 1; }
    __forceinline const Tags_1412B4450& tags() const { return pTags != nullptr ? *pTags : *reinterpret_cast<Context_141460F00*>(Context_default_instance_)->pTags; }
    __forceinline Tags_1412B4450* mutable_tags() { return static_cast<Tags_1412B4450*>(sub_00000001412B4450(reinterpret_cast<Message_1412B4450*>(this))); }
};
__forceinline void Sort(Iterator itFirst, Iterator itLast, Less tLess) { sub_0000000141462060(itFirst, itLast, itLast - itFirst, tLess); }

__forceinline void Once(Names& tNames)
{
        Sort(tNames.begin(), tNames.end(), Less());
        const Iterator itEnd = Unique(tNames.begin(), tNames.end(), Equal());
        const Names tOnce(tNames.begin(), itEnd);
        tNames.CopyFrom(tOnce);
}
__forceinline void OnceP(Names* pNames)
{
        Sort(pNames->begin(), pNames->end(), Less());
        const Iterator itEnd = Unique(pNames->begin(), pNames->end(), Equal());
        const Names tOnce(pNames->begin(), itEnd);
        pNames->CopyFrom(tOnce);
}
__forceinline Iterator SortOnce(Iterator itFirst, Iterator itLast)
{
    Sort(itFirst, itLast, Less());
    return Unique(itFirst, itLast, Equal());
}
// Leaves each name in the list once, in order.
// 0x00000001414610D0
void sub_00000001414610D0(Context_141460F00& tContext)
{
    if (tContext.has_tags() && tContext.tags().tNames.nSize > 1)
    {
        Tags_1412B4450* const pTags = tContext.mutable_tags();
        Sort(pTags->tNames.begin(), pTags->tNames.end(), Less());
        const Iterator itEnd = Unique(pTags->tNames.begin(), pTags->tNames.end(), Equal());
        const Names tOnce(pTags->tNames.begin(), itEnd);
        pTags->tNames.CopyFrom(tOnce);
    }
}
