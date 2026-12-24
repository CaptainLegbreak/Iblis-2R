typedef unsigned long long uint64_t;
uint64_t sub_000000014005F960(const void* key, uint64_t len);   // 0x000000014005F960

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_140C2E2D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct Node_140C2E2D0
{
    Node_140C2E2D0* pNext;                  // 0x00
    String_140C2E2D0 tKey;                  // 0x08
};
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60

struct Object_141319730;
void sub_0000000141319730(Object_141319730* pObject);   // 0x0000000141319730
// iblis: differs LTCG dropped the three unused arguments here: only the object is passed

struct Value_1412CD950
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
};
struct Map_1412CD950
{
    Value_1412CD950* Get(const unsigned long long& nKey);   // 0x00000001412CD950
};
struct Map_141288210;
typedef unsigned long long Size;
Size sub_0000000141288210(Map_141288210* pMap, const unsigned long long* pKey);   // 0x0000000141288210

class Lock_1412FB2A0
{
public:
    virtual void Slot0();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct Guard_1412FB2A0
{
    Lock_1412FB2A0* pLock;
    Guard_1412FB2A0(Lock_1412FB2A0* p) : pLock(p) { pLock->Lock(0); }
    ~Guard_1412FB2A0() { pLock->Unlock(); }
};

struct Node_1412FB2A0
{
    Node_1412FB2A0* pNext;                  // 0x00
    char aValue[8];                         // 0x08
};

struct Registry_1412FB2A0
{
    char pad000[0x20];
    Lock_1412FB2A0* pLock;                  // 0x020
    char pad028[0x218 - 0x28];
    unsigned long long nBucketCount;        // 0x218
    Node_1412FB2A0** ppBuckets;             // 0x220
    unsigned long long nCount;              // 0x228
    char pad230[0x2C8 - 0x230];
    Map_1412CD950 tNames;                   // 0x2C0

    void Remove(unsigned long long nKey);
};

// 0x00000001412FB2A0
void Registry_1412FB2A0::Remove(unsigned long long nKey)
{
    Guard_1412FB2A0 tGuard(pLock);
    Value_1412CD950* pName = tNames.Get(nKey);
    String_1400357E0 sName;
    sub_000000014005CDB0(&sName, pName->pData, pName->nSize);
    sub_0000000141288210((Map_141288210*)&tNames, &nKey);
    if (Node_1412FB2A0** ppBucketList = ppBuckets)
    {
        unsigned long long nHash = sub_000000014005F960(sName.pData, sName.nSize);
        unsigned long long nIndex = (nBucketCount - 1) & nHash;
        Node_1412FB2A0** ppLink = (Node_1412FB2A0**)sub_0000000140064A60(nIndex, (Node_140C2E2D0**)&ppBucketList[nIndex], (String_140C2E2D0*)&sName);
        if (Node_1412FB2A0* pNode = *ppLink)
        {
            Node_1412FB2A0* pNext = pNode->pNext;
            sub_0000000141319730((Object_141319730*)pNode->aValue);
            sub_0000000140B3AC60()->Free(pNode);
            *ppLink = pNext;
            --nCount;
        }
    }
    if (!(sName.nCapacity & 0x8000000000000000ull))
    {
        char* p = sName.pData;
        sub_0000000140B3AC60()->Free(p);
    }
}
