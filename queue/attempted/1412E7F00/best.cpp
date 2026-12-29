// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the inline buffer
    char aBuffer[16];                       // 0x18

    inline String_1400357E0(const String_1400357E0& t) 
{ sub_000000014005CDB0(this, t.pData, t.nSize); }
    const char* c_str() const { return pData; }
    unsigned long long size() const { return nSize; }
    __forceinline String_1400357E0(const char* p, unsigned long long n) { sub_000000014005CDB0(this, p, n); }
    __forceinline ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* const p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
// What is known of a relay: its name, class, use and place.
struct Place_1412E7F00
{
    int nClass;                             // 0x00
    int nUsed;                              // 0x04
    int nState;                             // 0x08

    __forceinline Place_1412E7F00(const Place_1412E7F00& t) : nClass(t.nClass), nUsed(t.nUsed), nState(t.nState) {}
};
struct Load_1412E7F00
{
    unsigned long long a0x00[3];            // 0x00
    int nPending;                           // 0x18

    __forceinline Load_1412E7F00(const Load_1412E7F00& t) : a0x00{t.a0x00[0], t.a0x00[1], t.a0x00[2]}, nPending(t.nPending) {}
};
struct Relay_1412E7F00
{
    String_1400357E0 tName;                 // 0x00
    Place_1412E7F00 tUse;                   // 0x28
    String_1400357E0 tPlace;                // 0x38
    Load_1412E7F00 tLoad;                   // 0x60
    String_1400357E0 tRegion;               // 0x80
    bool b0xa8;                             // 0xa8

    __forceinline Relay_1412E7F00(const Relay_1412E7F00& t)
        : tName(t.tName), tUse(t.tUse), tPlace(t.tPlace), tLoad(t.tLoad), tRegion(t.tRegion), b0xa8(t.b0xa8) {}
    int Used() const { return tUse.nUsed; }
    int Pending() const { return tLoad.nPending; }
    __forceinline ~Relay_1412E7F00() {}
};
struct Node_1412E7F00
{
    Node_1412E7F00* pNext;                  // 0x00
    Relay_1412E7F00 tValue;                 // 0x08
};
struct Iterator_1412E7F00
{
    Node_1412E7F00* pNode;                  // 0x00
    Node_1412E7F00** ppBucket;              // 0x08
    Node_1412E7F00** ppEnd;                 // 0x10

    const Relay_1412E7F00& operator*() const { return pNode->tValue; }
    bool operator!=(const Iterator_1412E7F00& t) const { return pNode != t.pNode; }
    Iterator_1412E7F00& operator++()
    {
        if (pNode)
        {
            pNode = pNode->pNext;
            if (pNode)
                return *this;
        }
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
        return *this;
    }
};
struct Limits_1412E7F00
{
    int n0x00;                              // 0x00
    int nMost;                              // 0x04
};
struct HasRoom_1412E7F00
{
    const int* pState;                      // 0x00
    const Limits_1412E7F00* pLimits;        // 0x08

    bool operator()(const Relay_1412E7F00& t) const
    {
        return (&t.tLoad)->nPending + (&t.tUse)->nUsed < pLimits->nMost && t.tUse.nState == *pState;
    }
};

// Counts the relays in the given state that still have room.
// 0x00000001412E7F00
long long sub_00000001412E7F00(Iterator_1412E7F00 tFirst, Iterator_1412E7F00 tLast, HasRoom_1412E7F00 tTest)
{
    long long nCount = 0;
    for (; tFirst != tLast; ++tFirst)
    {
        if (tTest(Relay_1412E7F00(*tFirst)))
            ++nCount;
    }
    return nCount;
}
