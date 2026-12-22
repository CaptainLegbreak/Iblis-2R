extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#include <atomic>

extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// non-original: a one-member struct around a pointer; it decides which registers the compiler hands out.
template<class T> struct Pointer_14091C340
{
    T* p;                                   // 0x00
};

struct String_140035890;
struct View_140111C30;
String_140035890* sub_0000000140111C30(String_140035890* pString, const View_140111C30* pView);   // 0x0000000140111C30

// A name with a 0x9A-character buffer of its own; the capacity's top bit marks storage it does not own.
struct Name_14091C340
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                     // 0x18

    Name_14091C340(const Name_14091C340& tOther) { sub_0000000140111C30((String_140035890*)this, (const View_140111C30*)&tOther); }
    ~Name_14091C340()
    {
        if (!bNotOwned)
        {
            Pointer_14091C340<char> tOld;
            tOld.p = pData;
            sub_0000000140BB4BD0()->Free(tOld.p);
        }
    }
};

unsigned long long sub_0000000140064860(const void* key, unsigned long long len);   // 0x0000000140064860
struct Node_140CA9E50;
struct String_140CA9E50;
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0

struct Node_14091C340
{
    Node_14091C340* pNext;                          // 0x00
    char* pText;                            // 0x08
    unsigned long long nSize;               // 0x10
    long long nCapacity;                    // 0x18: negative when the text is not owned

    ~Node_14091C340()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pText;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct Map_14091C340
{
    unsigned long long nBuckets;            // 0x00
    Node_14091C340** ppBuckets;                     // 0x08
    unsigned long long nCount;              // 0x10

    __forceinline void Erase(const Name_14091C340& tKey)
    {
        if (Node_14091C340** ppData = ppBuckets)
        {
            const unsigned long long nHash = sub_0000000140064860(tKey.pData, tKey.nSize);
            const unsigned long long nIndex = nHash & (nBuckets - 1);
            Node_14091C340** ppLink = (Node_14091C340**)sub_0000000140069FB0(nIndex, (Node_140CA9E50**)&ppData[nIndex], (const String_140CA9E50*)&tKey);
            if (Node_14091C340* pNode = *ppLink)
            {
                Node_14091C340* pNext = pNode->pNext;
                pNode->~Node_14091C340();
                sub_0000000140BB4BD0()->Free(pNode);
                *ppLink = pNext;
                --nCount;
            }
        }
    }
};

void sub_0000000140BC8180(void* pList, char* pObject);   // 0x0000000140BC8180

struct Lock_14091C340
{
    void* pLock;

    Lock_14091C340(void* p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    ~Lock_14091C340() { ReleaseSRWLockExclusive(pLock); }
};

struct Pool_14091C340
{
    char aData[0x98];                       // 0x00

    void* pLock;                            // 0x98

    __forceinline void Free(void* pMemory)
    {
        Lock_14091C340 tLock(&pLock);
        sub_0000000140BC8180(this, (char*)pMemory);
    }
};

struct Registry_14091C340
{
    void* pLock;                            // 0x00
    Map_14091C340 tMap;                             // 0x08
    char aUnk20[0x10];                      // 0x20
    Pool_14091C340 tPool;                          // 0x30
};

struct Instance_1415BB0D0;
Instance_1415BB0D0* sub_000000014085BA30();   // 0x000000014085BA30

struct Resource_14091C340
{
    virtual void Slot0();
    virtual void Destroy(int nFlags);

    Name_14091C340 tName;                           // 0x08
    int nUnkC0;                             // 0xC0
    std::atomic<int> nUses;                 // 0xC4

    void Release();
};

void sub_000000014091B9E0(Resource_14091C340* pResource);   // 0x000000014091B9E0

// Drops one use. The last one takes the resource out of the registry by its name, destroys it and gives its memory back to
// the pool.
// 0x000000014091C340
void Resource_14091C340::Release()
{
    Pointer_14091C340<Registry_14091C340> tRegistry;
    tRegistry.p = (Registry_14091C340*)((char*)sub_000000014085BA30() + 0x164C8);
    Lock_14091C340 tLock(&tRegistry.p->pLock);
    if (nUses.fetch_sub(1) == 1)
    {
        Name_14091C340 tKey(tName);
        tRegistry.p->tMap.Erase(tKey);
        // Non-original, no code: one more use, which settles the order in which the registers are given out.
        if ((int)(long long)(tRegistry.p)) { _ReadWriteBarrier(); }
        sub_000000014091B9E0(this);
        Destroy(0);
        tRegistry.p->tPool.Free(this);
    }
}
