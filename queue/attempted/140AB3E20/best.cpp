#include <intrin.h>
#include <atomic>

extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockShared(void** pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockShared(void** pLock);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long nMilliseconds);

// Takes a reader-writer spin lock for reading: readers count down from -1, a writer stores its thread id plus one.
// A thread that already holds it for writing gets no lock back and reads under its own.
inline volatile long long* LockShared_140AB3E20(volatile long long* pLock)
{
    long long nValue = _InterlockedCompareExchange64(pLock, -1, 0);
    if (nValue == 0)
    {
        return pLock;
    }
    if (nValue > 0 && nValue == (long long)GetCurrentThreadId() + 1)
    {
        return nullptr;
    }
    for (;;)
    {
        while (nValue <= 0)
        {
            long long nPrevious = _InterlockedCompareExchange64(pLock, nValue - 1, nValue);
            if (nPrevious == nValue)
            {
                return pLock;
            }
            nValue = nPrevious;
        }

        int nSpins = 1000;
        do
        {
            if (--nSpins <= 0)
            {
                Sleep(0);
                nSpins += 100000;
            }
            _mm_pause();
            nValue = _InterlockedCompareExchange64(pLock, -1, 0);
            if (nValue == 0)
            {
                return pLock;
            }
        } while (nValue > 0);
    }
}

class Shared_140AB3E20
{
public:
    virtual ~Shared_140AB3E20();
    virtual void Destroy();

    void AddRef()
    {
        m_nRefs.fetch_add(1);
    }

    void Release()
    {
        if (--m_nRefs == 0)
        {
            Destroy();
        }
    }

    std::atomic<int> m_nRefs;               // 0x08
    char pad0C[0x38 - 0x0C];
    volatile long long m_nLock;             // 0x38
};

class SharedPtr_140AB3E20
{
public:
    SharedPtr_140AB3E20() : m_p(nullptr) {}
    SharedPtr_140AB3E20(Shared_140AB3E20* p) : m_p(p)
    {
        if (m_p)
        {
            m_p->AddRef();
        }
    }
    ~SharedPtr_140AB3E20()
    {
        if (m_p)
        {
            m_p->Release();
        }
    }

    Shared_140AB3E20* m_p;
};

// A pointer that holds a reference and, while it lives, the object's spin lock for reading.
struct ReadRef_140AB3E20
{
    ReadRef_140AB3E20() : m_p(nullptr), m_pLock(nullptr) {}
    ReadRef_140AB3E20(Shared_140AB3E20* p)
    {
        m_pLock = LockShared_140AB3E20(&p->m_nLock);
        m_p = p;
        if (m_p)
        {
            m_p->AddRef();
        }
    }
    ~ReadRef_140AB3E20();

    Shared_140AB3E20* m_p;
    volatile long long* m_pLock;
};

struct Entry_140AB3E20
{
    unsigned long long nKey;
    Shared_140AB3E20* pValue;               // 0x08
};

inline unsigned long long Hash_140AB3E20(unsigned long long nKey)
{
    nKey ^= nKey >> 33;
    nKey *= 0xFF51AFD7ED558CCDull;
    nKey ^= nKey >> 33;
    nKey *= 0xC4CEB9FE1A85EC53ull;
    nKey ^= nKey >> 33;
    return nKey;
}

class Registry_140AB3E20
{
public:
    ReadRef_140AB3E20 Find(unsigned long long nKey);

    unsigned int FindIndex(unsigned long long nKey)
    {
        unsigned long long nHash = Hash_140AB3E20(nKey);
        if (!m_pBuckets)
        {
            return 0xFFFFFFFF;
        }
        for (unsigned int nIndex = m_pBuckets[nHash & (m_nBuckets - 1)]; nIndex != 0xFFFFFFFF; nIndex = m_pNext[nIndex])
        {
            if (m_pEntries[nIndex].nKey == nKey)
            {
                return nIndex;
            }
        }
        return 0xFFFFFFFF;
    }

    Entry_140AB3E20* FindEntry(unsigned long long nKey)
    {
        unsigned int nIndex = FindIndex(nKey);
        return nIndex == 0xFFFFFFFF ? nullptr : &m_pEntries[nIndex];
    }

    void* m_p00;
    void* m_tLock;                          // 0x08
    void* m_p10;
    unsigned int* m_pBuckets;               // 0x18
    Entry_140AB3E20* m_pEntries;            // 0x20
    unsigned int* m_pNext;                  // 0x28
    unsigned long long m_n30;
    unsigned int m_nBuckets;                // 0x38
};

// Looks the key up under the registry's shared lock and returns the object with its own read lock held, or an
// empty reference when the key is unknown.
// 0x0000000140AB3E20
ReadRef_140AB3E20 Registry_140AB3E20::Find(unsigned long long nKey)
{
    AcquireSRWLockShared(&m_tLock);
    Entry_140AB3E20* pEntry = FindEntry(nKey);
    if (!pEntry)
    {
        ReleaseSRWLockShared(&m_tLock);
        return ReadRef_140AB3E20();
    }
    SharedPtr_140AB3E20 pFound(pEntry->pValue);
    ReleaseSRWLockShared(&m_tLock);
    return ReadRef_140AB3E20(pFound.m_p);
}
