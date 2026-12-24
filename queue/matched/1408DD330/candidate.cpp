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
template<class T> struct Pointer_1408DD330
{
    T* p;                                   // 0x00
};

struct String_1400357E0;
struct View_1400F2880;
String_1400357E0* sub_00000001400F2880(String_1400357E0* pString, const View_1400F2880* pView);   // 0x00000001400F2880

// A name with a 0x9A-character buffer of its own; the capacity's top bit marks storage it does not own.
struct Name_1408DD330
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                     // 0x18

    Name_1408DD330(const Name_1408DD330& tOther) { sub_00000001400F2880((String_1400357E0*)this, (const View_1400F2880*)&tOther); }
    ~Name_1408DD330()
    {
        if (!bNotOwned)
        {
            Pointer_1408DD330<char> tOld;
            tOld.p = pData;
            sub_0000000140B3AC60()->Free(tOld.p);
        }
    }
};

unsigned long long sub_000000014005F960(const void* key, unsigned long long len);   // 0x000000014005F960
struct Node_140C2E2D0;
struct String_140C2E2D0;
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60

struct Node_1408DD330
{
    Node_1408DD330* pNext;                          // 0x00
    char* pText;                            // 0x08
    unsigned long long nSize;               // 0x10
    long long nCapacity;                    // 0x18: negative when the text is not owned

    ~Node_1408DD330()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pText;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct Map_1408DD330
{
    unsigned long long nBuckets;            // 0x00
    Node_1408DD330** ppBuckets;                     // 0x08
    unsigned long long nCount;              // 0x10

    __forceinline void Erase(const Name_1408DD330& tKey)
    {
        if (Node_1408DD330** ppData = ppBuckets)
        {
            const unsigned long long nHash = sub_000000014005F960(tKey.pData, tKey.nSize);
            const unsigned long long nIndex = nHash & (nBuckets - 1);
            Node_1408DD330** ppLink = (Node_1408DD330**)sub_0000000140064A60(nIndex, (Node_140C2E2D0**)&ppData[nIndex], (const String_140C2E2D0*)&tKey);
            if (Node_1408DD330* pNode = *ppLink)
            {
                Node_1408DD330* pNext = pNode->pNext;
                pNode->~Node_1408DD330();
                sub_0000000140B3AC60()->Free(pNode);
                *ppLink = pNext;
                --nCount;
            }
        }
    }
};

void sub_0000000140B4DDE0(void* pList, char* pObject);   // 0x0000000140B4DDE0

struct Lock_1408DD330
{
    void* pLock;

    Lock_1408DD330(void* p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    ~Lock_1408DD330() { ReleaseSRWLockExclusive(pLock); }
};

struct Pool_1408DD330
{
    char aData[0x98];                       // 0x00

    void* pLock;                            // 0x98

    __forceinline void Free(void* pMemory)
    {
        Lock_1408DD330 tLock(&pLock);
        sub_0000000140B4DDE0(this, (char*)pMemory);
    }
};

struct Registry_1408DD330
{
    void* pLock;                            // 0x00
    Map_1408DD330 tMap;                             // 0x08
    char aUnk20[0x10];                      // 0x20
    Pool_1408DD330 tPool;                          // 0x30
};

struct Handle_14090BB60
{
    void* pObject;                          // 0x00
    void* pExtra;                           // 0x08
};
void sub_000000014090BB60(Handle_14090BB60* pHandle);   // 0x000000014090BB60

struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880

struct Resource_1408DD330
{
    virtual void Slot0();
    virtual void Destroy(int nFlags);

    Name_1408DD330 tName;                           // 0x08
    int nUnkC0;                             // 0xC0
    std::atomic<int> nUses;                 // 0xC4
    int nUnkC8;                             // 0xC8
    Handle_14090BB60 tHandle;               // 0xD0

    void Release();
};

// Drops one use. The last one takes the resource out of the registry by its name, destroys it and gives its memory back to
// the pool.
// 0x00000001408DD330
void Resource_1408DD330::Release()
{
    Pointer_1408DD330<Registry_1408DD330> tRegistry;
    tRegistry.p = (Registry_1408DD330*)((char*)sub_00000001407EA880() + 0x160A8);
    bool bLast = false;
    {
        Lock_1408DD330 tLock(&tRegistry.p->pLock);
        if (nUses.fetch_sub(1) == 1)
        {
            Name_1408DD330 tKey(tName);
            tRegistry.p->tMap.Erase(tKey);
            bLast = true;
        }
    }
    if (bLast)
    {
        sub_000000014090BB60(&tHandle);
        Destroy(0);
        tRegistry.p->tPool.Free(this);
    }
}
