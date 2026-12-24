// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
// noalias (non-original): the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_1400357E0() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
    static void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
};
extern "C" int memcmp(const void* a, const void* b, unsigned long long n);
// noalias (non-original): the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) unsigned long long sub_000000014005F960(const void* pText, unsigned long long nLength);   // 0x000000014005F960
struct Node_140C2E2D0;
struct String_140C2E2D0;
// noalias (non-original): the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60
struct Map_1412AD520;
// noalias (non-original): the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) void** sub_00000001412AD520(Map_1412AD520* pMap, const String_140C2E2D0* pKey);   // 0x00000001412AD520
struct Map_140063F50;
// noalias (non-original): the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) void sub_0000000140063F50(Map_140063F50* pMap);   // 0x0000000140063F50
struct View_1412D8540
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    View_1412D8540(const String_1400357E0& t) { nSize = t.nSize; pData = t.pData; }
};
struct Node_1412D8540
{
    Node_1412D8540* pNext;                          // 0x00
    String_1400357E0 tKey;                  // 0x08
    void* pValue;                           // 0x30
};
struct Map_1412D8540
{
    unsigned long long nBuckets;            // 0x00
    Node_1412D8540** ppBuckets;                     // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    Map_1412D8540() : nBuckets(8) { nCount = 0; ppBuckets = nullptr; fMaxLoad = 1.0f; }
    ~Map_1412D8540() { sub_0000000140063F50(reinterpret_cast<Map_140063F50*>(this)); }
    void*& operator[](const String_1400357E0& tKey) { return *sub_00000001412AD520(reinterpret_cast<Map_1412AD520*>(this), reinterpret_cast<const String_140C2E2D0*>(&tKey)); }
    static int Text(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
    {
        unsigned long long nCompare = nRight >= nLeft ? nLeft : nRight;
        if (nCompare)
        {
            int nResult = memcmp(pLeft, pRight, nCompare);
            if (nResult)
                return nResult;
        }
        return (int)(nLeft - nRight);
    }
    bool Contains(const String_1400357E0& tText) const
    {
        if (!ppBuckets)
            return false;
        const unsigned long long nSize = tText.nSize;
        const char* const pData = tText.pData;
        for (Node_1412D8540* pNode = ppBuckets[sub_000000014005F960(pData, nSize) & (nBuckets - 1)]; pNode; pNode = pNode->pNext)
        {
            if (Text(pData, nSize, pNode->tKey.pData, pNode->tKey.nSize) == 0)
                return true;
        }
        return false;
    }
    Node_1412D8540* FindCall(const String_1400357E0& tKey) const
    {
        Node_1412D8540** pp = ppBuckets;
        if (!pp)
            return nullptr;
        const View_1412D8540 tView(tKey);
        const unsigned long long nIndex = sub_000000014005F960(tView.pData, tView.nSize) & (nBuckets - 1);
        // the function ignores its first argument; what the original passes isn't known
        return *(Node_1412D8540**)sub_0000000140064A60(0, (Node_140C2E2D0**)&pp[nIndex], (const String_140C2E2D0*)&tKey);
    }
};
struct Attribute_1412D8540
{
    char a00[0x38];
    const String_1400357E0* pName;          // 0x38
    void* pValue;                           // 0x40
};
template <class T> struct Iterator_1412D8540
{
    T* const* pp;                           // 0x00

    Iterator_1412D8540(T* const* p) : pp(p) {}
    T& operator*() const { return **pp; }
    Iterator_1412D8540& operator++() { ++pp; return *this; }
    bool operator!=(const Iterator_1412D8540& t) const { return pp != t.pp; }
};
template <class T> struct Repeated_1412D8540
{
    T** ppItems;                            // 0x00
    int nItems;                             // 0x08
    int nReserved;                          // 0x0C

    Iterator_1412D8540<T> begin() const { return ppItems; }
    Iterator_1412D8540<T> end() const { return ppItems + nItems; }
};
struct Raw_1412D8540
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18
};
struct Object_1412D8540
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsReady();

    char a008[0x2D8];                       // 0x008
    Repeated_1412D8540<const String_1400357E0> tNames;   // 0x2E0
    char a2F0[0x58];                        // 0x2F0
    Repeated_1412D8540<const Attribute_1412D8540> tAttributes;   // 0x348

    bool HasGroup();
};

// Collects the attributes and the names without one, and says whether "igr" is among them.
// 0x00000001412D8540
bool Object_1412D8540::HasGroup()
{
    if (!IsReady())
        return false;
    Map_1412D8540 tMap;
    for (const Attribute_1412D8540& t : tAttributes)
        tMap[*t.pName] = t.pValue;
    for (const String_1400357E0& t : tNames)
    {
        if (!tMap.Contains(t))
            tMap[t] = nullptr;
    }
    Raw_1412D8540 tGroup;
    String_1400357E0::sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(&tGroup), "igr", 3);
    char* const pGroup = tGroup.pData;
    const bool bHas = tMap.FindCall(reinterpret_cast<const String_1400357E0&>(tGroup)) != nullptr;
    if (!(tGroup.nCapacity & 0x8000000000000000ull))
        sub_0000000140B3AC60()->Free(pGroup);
    return bHas;
}
