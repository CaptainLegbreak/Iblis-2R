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
template<class T> struct Pointer_1406435A0
{
    T* p;                                   // 0x00
};

struct String_140035890;
struct View_140111C30;
String_140035890* sub_0000000140111C30(String_140035890* pString, const View_140111C30* pView);   // 0x0000000140111C30

// A name with a 0x9A-character buffer of its own; the capacity's top bit marks storage it does not own.
struct Name_1406435A0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                     // 0x18

    Name_1406435A0(const Name_1406435A0& tOther) { sub_0000000140111C30((String_140035890*)this, (const View_140111C30*)&tOther); }
    ~Name_1406435A0()
    {
        if (!bNotOwned)
        {
            Pointer_1406435A0<char> tOld;
            tOld.p = pData;
            sub_0000000140BB4BD0()->Free(tOld.p);
        }
    }
};

unsigned long long sub_0000000140064860(const void* key, unsigned long long len);   // 0x0000000140064860
struct Node_140CA9E50;
struct String_140CA9E50;
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0

struct Node_1406435A0
{
    Node_1406435A0* pNext;                          // 0x00
    char* pText;                            // 0x08
    unsigned long long nSize;               // 0x10
    long long nCapacity;                    // 0x18: negative when the text is not owned

    ~Node_1406435A0()
    {
        if (nCapacity >= 0)
        {
            Pointer_1406435A0<char> tOld;
            tOld.p = pText;
            sub_0000000140BB4BD0()->Free(tOld.p);
        }
    }
};

struct Map_1406435A0
{
    unsigned long long nBuckets;            // 0x00
    Node_1406435A0** ppBuckets;                     // 0x08
    unsigned long long nCount;              // 0x10

    __forceinline void Erase(const Name_1406435A0& tKey)
    {
        if (Node_1406435A0** ppData = ppBuckets)
        {
            const unsigned long long nHash = sub_0000000140064860(tKey.pData, tKey.nSize);
            const unsigned long long nIndex = nHash & (nBuckets - 1);
            Node_1406435A0** ppLink = (Node_1406435A0**)sub_0000000140069FB0(nIndex, (Node_140CA9E50**)&ppData[nIndex], (const String_140CA9E50*)&tKey);
            Pointer_1406435A0<Node_1406435A0> tNode;
            tNode.p = *ppLink;
            if (tNode.p)
            {
                Node_1406435A0* pNext = tNode.p->pNext;
                tNode.p->~Node_1406435A0();
                sub_0000000140BB4BD0()->Free(tNode.p);
                *ppLink = pNext;
                --nCount;
            }
        }
    }
};

void sub_0000000140BC8180(void* pList, char* pObject);   // 0x0000000140BC8180

struct Lock_1406435A0
{
    void* pLock;

    Lock_1406435A0(void* p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    ~Lock_1406435A0() { ReleaseSRWLockExclusive(pLock); }
};

struct Pool_1406435A0
{
    char aData[0x98];                       // 0x00

    void* pLock;                            // 0x98

    __forceinline void Free(void* pMemory)
    {
        Lock_1406435A0 tLock(&pLock);
        sub_0000000140BC8180(this, (char*)pMemory);
    }
};

struct Registry_1406435A0
{
    void* pLock;                            // 0x00
    Map_1406435A0 tMap;                             // 0x08
    char aUnk20[0x10];                      // 0x20
    Pool_1406435A0 tPool;                          // 0x30
};

struct Registry_1406156B0;
Registry_1406156B0* sub_00000001406156B0();   // 0x00000001406156B0

struct Resource_1406435A0
{
    virtual void Slot0();
    virtual void Destroy(int nFlags);

    Name_1406435A0 tName;                           // 0x08
    int nUnkC0;                             // 0xC0
    std::atomic<int> nUses;                 // 0xC4
    char aUnkC8[0x1C8];                     // 0x0C8
    void* pData290;                         // 0x290

    void Release();
};

// Drops one use. The last one takes the resource out of the registry by its name, destroys it and gives its memory back to
// the pool.
// 0x00000001406435A0
void Resource_1406435A0::Release()
{
    Pointer_1406435A0<Registry_1406435A0> tRegistry;
    tRegistry.p = (Registry_1406435A0*)((char*)sub_00000001406156B0() + 0x1640);
    bool bLast = false;
    {
        Lock_1406435A0 tLock(&tRegistry.p->pLock);
        if (nUses.fetch_sub(1) == 1)
        {
            Name_1406435A0 tKey(tName);
            tRegistry.p->tMap.Erase(tKey);
            bLast = true;
        }
    }
    if (bLast)
    {
        sub_0000000140BB4BD0()->Free(pData290);
        pData290 = nullptr;
        Destroy(0);
        tRegistry.p->tPool.Free(this);
    }
}
