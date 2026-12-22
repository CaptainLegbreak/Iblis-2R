typedef unsigned long long uint64_t;
uint64_t sub_0000000140064860(const void* key, uint64_t len);   // 0x0000000140064860

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_140CA9E50
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct Node_140CA9E50
{
    Node_140CA9E50* pNext;                  // 0x00
    String_140CA9E50 tKey;                  // 0x08
};
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0

struct Object_1413A8470;
void sub_00000001413A8470(Object_1413A8470* pObject);   // 0x00000001413A8470
// iblis: differs LTCG dropped the three unused arguments here: only the object is passed

struct Value_141358BF0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
};
struct Map_141358BF0
{
    Value_141358BF0* Get(const unsigned long long& nKey);   // 0x0000000141358BF0
};
struct Map_14130E800;
typedef unsigned long long Size;
Size sub_000000014130E800(Map_14130E800* pMap, const unsigned long long* pKey);   // 0x000000014130E800

class Lock_141389CD0
{
public:
    virtual void Slot0();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct Guard_141389CD0
{
    Lock_141389CD0* pLock;
    Guard_141389CD0(Lock_141389CD0* p) : pLock(p) { pLock->Lock(0); }
    ~Guard_141389CD0() { pLock->Unlock(); }
};

struct Node_141389CD0
{
    Node_141389CD0* pNext;                  // 0x00
    char aValue[8];                         // 0x08
};

struct Registry_141389CD0
{
    char pad000[0x20];
    Lock_141389CD0* pLock;                  // 0x020
    char pad028[0x218 - 0x28];
    unsigned long long nBucketCount;        // 0x218
    Node_141389CD0** ppBuckets;             // 0x220
    unsigned long long nCount;              // 0x228
    char pad230[0x2C0 - 0x230];
    Map_141358BF0 tNames;                   // 0x2C0

    void Remove(unsigned long long nKey);
};

// 0x0000000141389CD0
void Registry_141389CD0::Remove(unsigned long long nKey)
{
    Guard_141389CD0 tGuard(pLock);
    Value_141358BF0* pName = tNames.Get(nKey);
    String_140035890 sName;
    sub_000000014005CDA0(&sName, pName->pData, pName->nSize);
    sub_000000014130E800((Map_14130E800*)&tNames, &nKey);
    if (Node_141389CD0** ppBucketList = ppBuckets)
    {
        unsigned long long nHash = sub_0000000140064860(sName.pData, sName.nSize);
        unsigned long long nIndex = (nBucketCount - 1) & nHash;
        Node_141389CD0** ppLink = (Node_141389CD0**)sub_0000000140069FB0(nIndex, (Node_140CA9E50**)&ppBucketList[nIndex], (String_140CA9E50*)&sName);
        if (Node_141389CD0* pNode = *ppLink)
        {
            Node_141389CD0* pNext = pNode->pNext;
            sub_00000001413A8470((Object_1413A8470*)pNode->aValue);
            sub_0000000140BB4BD0()->Free(pNode);
            *ppLink = pNext;
            --nCount;
        }
    }
    if (!(sName.nCapacity & 0x8000000000000000ull))
    {
        char* p = sName.pData;
        sub_0000000140BB4BD0()->Free(p);
    }
}
