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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// non-original: a one-member struct around a pointer; it decides which registers the compiler hands out.
template<class T> struct Pointer_1405D3C30
{
    T* p;                                   // 0x00
};

struct String_1400357E0;
struct View_1400F2880;
String_1400357E0* sub_00000001400F2880(String_1400357E0* pString, const View_1400F2880* pView);   // 0x00000001400F2880

// A name with a 0x9A-character buffer of its own; the capacity's top bit marks storage it does not own.
struct Name_1405D3C30
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                     // 0x18

    Name_1405D3C30(const Name_1405D3C30& tOther) { sub_00000001400F2880((String_1400357E0*)this, (const View_1400F2880*)&tOther); }
    ~Name_1405D3C30()
    {
        if (!bNotOwned)
        {
            Pointer_1405D3C30<char> tOld;
            tOld.p = pData;
            sub_0000000140B3AC60()->Free(tOld.p);
        }
    }
};

unsigned long long sub_000000014005F960(const void* key, unsigned long long len);   // 0x000000014005F960
struct Node_140C2E2D0;
struct String_140C2E2D0;
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60

struct Node_1405D3C30
{
    Node_1405D3C30* pNext;                          // 0x00
    char* pText;                            // 0x08
    unsigned long long nSize;               // 0x10
    long long nCapacity;                    // 0x18: negative when the text is not owned

    ~Node_1405D3C30()
    {
        if (nCapacity >= 0)
        {
            Pointer_1405D3C30<char> tOld;
            tOld.p = pText;
            sub_0000000140B3AC60()->Free(tOld.p);
        }
    }
};

struct Map_1405D3C30
{
    unsigned long long nBuckets;            // 0x00
    Node_1405D3C30** ppBuckets;                     // 0x08
    unsigned long long nCount;              // 0x10

    __forceinline void Erase(const Name_1405D3C30& tKey)
    {
        if (Node_1405D3C30** ppData = ppBuckets)
        {
            const unsigned long long nHash = sub_000000014005F960(tKey.pData, tKey.nSize);
            const unsigned long long nIndex = nHash & (nBuckets - 1);
            Node_1405D3C30** ppLink = (Node_1405D3C30**)sub_0000000140064A60(nIndex, (Node_140C2E2D0**)&ppData[nIndex], (const String_140C2E2D0*)&tKey);
            Pointer_1405D3C30<Node_1405D3C30> tNode;
            tNode.p = *ppLink;
            if (tNode.p)
            {
                Node_1405D3C30* pNext = tNode.p->pNext;
                tNode.p->~Node_1405D3C30();
                sub_0000000140B3AC60()->Free(tNode.p);
                *ppLink = pNext;
                --nCount;
            }
        }
    }
};

void sub_0000000140B4DDE0(void* pList, char* pObject);   // 0x0000000140B4DDE0

struct Lock_1405D3C30
{
    void* pLock;

    Lock_1405D3C30(void* p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    ~Lock_1405D3C30() { ReleaseSRWLockExclusive(pLock); }
};

struct Pool_1405D3C30
{
    char aData[0x98];                       // 0x00

    void* pLock;                            // 0x98

    __forceinline void Free(void* pMemory)
    {
        Lock_1405D3C30 tLock(&pLock);
        sub_0000000140B4DDE0(this, (char*)pMemory);
    }
};

struct Registry_1405D3C30
{
    void* pLock;                            // 0x00
    Map_1405D3C30 tMap;                             // 0x08
    char aUnk20[0x10];                      // 0x20
    Pool_1405D3C30 tPool;                          // 0x30
};

struct Registry_1405A66C0;
Registry_1405A66C0* sub_00000001405A66C0();   // 0x00000001405A66C0

struct Resource_1405D3C30
{
    virtual void Slot0();
    virtual void Destroy(int nFlags);

    Name_1405D3C30 tName;                           // 0x08
    int nUnkC0;                             // 0xC0
    std::atomic<int> nUses;                 // 0xC4
    char aUnkC8[0x1C8];                     // 0x0C8
    void* pData290;                         // 0x290

    void Release();
};

// Drops one use. The last one takes the resource out of the registry by its name, destroys it and gives its memory back to
// the pool.
// 0x00000001405D3C30
void Resource_1405D3C30::Release()
{
    Pointer_1405D3C30<Registry_1405D3C30> tRegistry;
    tRegistry.p = (Registry_1405D3C30*)((char*)sub_00000001405A66C0() + 0x1640);
    bool bLast = false;
    {
        Lock_1405D3C30 tLock(&tRegistry.p->pLock);
        if (nUses.fetch_sub(1) == 1)
        {
            Name_1405D3C30 tKey(tName);
            tRegistry.p->tMap.Erase(tKey);
            bLast = true;
        }
    }
    if (bLast)
    {
        sub_0000000140B3AC60()->Free(pData290);
        pData290 = nullptr;
        Destroy(0);
        tRegistry.p->tPool.Free(this);
    }
}
