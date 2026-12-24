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
__declspec(noalias) IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_140035890() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    String_140035890(const String_140035890& t) { sub_000000014005CDA0(this, t.pData, t.nSize); }
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
    static void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
    String_140035890& append(const char* pText, unsigned long long nLength);   // 0x000000014005F130
    void reserve(unsigned long long nRequired);   // 0x000000014005CEC0
};
extern "C" int memcmp(const void* a, const void* b, unsigned long long n);
// noalias (non-original): the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) unsigned long long sub_0000000140064860(const void* pText, unsigned long long nLength);   // 0x0000000140064860
struct Node_140CA9E50;
struct String_140CA9E50;
// noalias (non-original): the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0
struct Map_141333FF0;
// noalias (non-original): the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) void** sub_0000000141333FF0(Map_141333FF0* pMap, const String_140CA9E50* pKey);   // 0x0000000141333FF0
struct Map_140069240;
// noalias (non-original): the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) void sub_0000000140069240(Map_140069240* pMap);   // 0x0000000140069240
struct View_1413643F0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    View_1413643F0(const String_140035890& t) { nSize = t.nSize; pData = t.pData; }
};
struct Node_1413643F0
{
    Node_1413643F0* pNext;                          // 0x00
    String_140035890 tKey;                  // 0x08
    void* pValue;                           // 0x30
};
struct Map_1413643F0
{
    unsigned long long nBuckets;            // 0x00
    Node_1413643F0** ppBuckets;                     // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    Map_1413643F0() : nBuckets(8) { nCount = 0; ppBuckets = nullptr; fMaxLoad = 1.0f; }
    ~Map_1413643F0() { sub_0000000140069240(reinterpret_cast<Map_140069240*>(this)); }
    void*& operator[](const String_140035890& tKey) { return *sub_0000000141333FF0(reinterpret_cast<Map_141333FF0*>(this), reinterpret_cast<const String_140CA9E50*>(&tKey)); }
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
    bool Contains(const String_140035890& tText) const
    {
        if (!ppBuckets)
            return false;
        const unsigned long long nSize = tText.nSize;
        const char* const pData = tText.pData;
        for (Node_1413643F0* pNode = ppBuckets[sub_0000000140064860(pData, nSize) & (nBuckets - 1)]; pNode; pNode = pNode->pNext)
        {
            if (Text(pData, nSize, pNode->tKey.pData, pNode->tKey.nSize) == 0)
                return true;
        }
        return false;
    }
    Node_1413643F0* FindCall(const String_140035890& tKey) const
    {
        Node_1413643F0** pp = ppBuckets;
        if (!pp)
            return nullptr;
        const View_1413643F0 tView(tKey);
        const unsigned long long nIndex = sub_0000000140064860(tView.pData, tView.nSize) & (nBuckets - 1);
        // the function ignores its first argument; what the original passes isn't known
        return *(Node_1413643F0**)sub_0000000140069FB0(0, (Node_140CA9E50**)&pp[nIndex], (const String_140CA9E50*)&tKey);
    }
};
struct Attribute_1413643F0
{
    char a00[0x38];
    const String_140035890* pName;          // 0x38
    void* pValue;                           // 0x40
};
template <class T> struct Iterator_1413643F0
{
    T* const* pp;                           // 0x00

    Iterator_1413643F0(T* const* p) : pp(p) {}
    T& operator*() const { return **pp; }
    Iterator_1413643F0& operator++() { ++pp; return *this; }
    bool operator!=(const Iterator_1413643F0& t) const { return pp != t.pp; }
};
template <class T> struct Repeated_1413643F0
{
    T** ppItems;                            // 0x00
    int nItems;                             // 0x08
    int nReserved;                          // 0x0C

    Iterator_1413643F0<T> begin() const { return ppItems; }
    Iterator_1413643F0<T> end() const { return ppItems + nItems; }
};
struct Raw_1413643F0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18
};
struct Object_1413643F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsReady();

    char a008[0x2D8];                       // 0x008
    Repeated_1413643F0<const String_140035890> tNames;   // 0x2E0
    char a2F0[0x58];                        // 0x2F0
    Repeated_1413643F0<const Attribute_1413643F0> tAttributes;   // 0x348

    bool HasGroup();
};

// Collects the attributes and the names without one, and says whether "igr" is among them.
// 0x00000001413643F0
bool Object_1413643F0::HasGroup()
{
    if (!IsReady())
        return false;
    Map_1413643F0 tMap;
    for (const Attribute_1413643F0& t : tAttributes)
        tMap[*t.pName] = t.pValue;
    for (const String_140035890& t : tNames)
    {
        if (!tMap.Contains(t))
            tMap[t] = nullptr;
    }
    Raw_1413643F0 tGroup;
    String_140035890::sub_000000014005CDA0(reinterpret_cast<String_140035890*>(&tGroup), "igr", 3);
    char* const pGroup = tGroup.pData;
    const bool bHas = tMap.FindCall(reinterpret_cast<const String_140035890&>(tGroup)) != nullptr;
    if (!(tGroup.nCapacity & 0x8000000000000000ull))
        sub_0000000140BB4BD0()->Free(pGroup);
    return bHas;
}
