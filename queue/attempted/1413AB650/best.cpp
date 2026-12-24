// iblis: std:c++17
#include <atomic>
#include <new>
#include <cstring>
// A string with its own storage.
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    static void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_1413A0190
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_1413A0190() : pData(aBuffer), nCapacity(15), bNotOwned(1) { nSize = 0; pData[0] = 0; }
    __forceinline Text_1413A0190(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Text_1413A0190(const Text_1413A0190& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    ~Text_1413A0190()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
};

struct CountsVirtual
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
};
// Counts the owners of a shared object.
struct Counts
{
    const void* pVtbl;                      // 0x00
    std::atomic<long> nUses;                // 0x08
    std::atomic<long> nWeaks;               // 0x0C

    __forceinline Counts() : nUses(1), nWeaks(1) {}
    // Takes a use, unless there is none left.
    __forceinline bool TryUse()
    {
        long n;
        do
        {
            n = nUses.load();
            if (n == 0)
                return false;
        } while (!nUses.compare_exchange_strong(n, n + 1));
        return true;
    }
    __forceinline void Release()
    {
        if (nUses.fetch_add(-1) == 1)
        {
            ((CountsVirtual*)this)->Destroy();
            if (nWeaks.fetch_add(-1) + -1 == 0)
                ((CountsVirtual*)this)->DeleteThis();
        }
    }
};
template <class T> struct Shared
{
    T* pObject;                             // 0x00
    Counts* pCounts;                        // 0x08

    __forceinline Shared() : pObject(nullptr), pCounts(nullptr) {}
    __forceinline Shared(T* p, Counts* c) : pObject(p), pCounts(c) {}
    __forceinline ~Shared()
    {
        if (pCounts)
            pCounts->Release();
    }
};
template <class T> struct Weak
{
    T* pObject;                             // 0x00
    Counts* pCounts;                        // 0x08

    __forceinline Shared<T> Lock() const
    {
        Counts* const p = pCounts;
        if (!p)
            return Shared<T>(nullptr, p);
        if (!p->TryUse())
            return Shared<T>();
        return Shared<T>(pObject, p);
    }
};
struct ByteVector_140104BA0
{
    unsigned char* pBegin;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};
unsigned char* sub_000000014024D890(ByteVector_140104BA0* pVector, unsigned char* pWhere, const unsigned char* pFirst, const unsigned char* pLast);   // 0x000000014024D890
extern char g_0000000141EBD570[];   // 0x0000000141EBD570
void sub_000000014132B5D0(void* pLog, const unsigned char* pData, unsigned long long nSize);   // 0x000000014132B5D0
struct Bytes : ByteVector_140104BA0
{
    __forceinline unsigned char* begin() { return pBegin; }
    __forceinline unsigned char* end() { return pBegin + nSize; }
    __forceinline unsigned long long size() const { return nSize; }
    __forceinline void Append(const unsigned char* pFirst, const unsigned char* pLast) { sub_000000014024D890(this, pBegin + nSize, pFirst, pLast); }
    __forceinline unsigned char* Erase(unsigned char* pFirst, unsigned char* pLast)
    {
        if (pFirst != pLast)
        {
            const unsigned long long nLeft = end() - pLast;
            memcpy(pFirst, pLast, nLeft);
            nSize = pFirst - pBegin + nLeft;
        }
        return pFirst;
    }
};
// Reads frames out of the bytes that came in.
struct Reader
{
    char a00[0xA8];
    bool bFailed;                           // 0xA8
    Bytes tBuffer;                          // 0xB0
    void* pFrame;                           // 0xC8
    char aD0[0x10];
    unsigned long long nRead;               // 0xE0

    void ReadHeader();   // 0x00000001413A9820
    bool ReadBody();   // 0x00000001413A9BB0
    __forceinline bool Feed(const unsigned char* pData, unsigned long long nSize)
    {
        if (bFailed)
            return false;
        if (nSize == 0)
            return true;
        tBuffer.Append(pData, pData + nSize);
        while (nRead < tBuffer.size())
        {
            if (!pFrame)
            {
                ReadHeader();
                if (bFailed)
                    return false;
                if (!pFrame)
                    break;
            }
            if (!ReadBody())
            {
                sub_000000014132B5D0(g_0000000141EBD570, nullptr, nSize);   // it never reads the second argument, so the original leaves it unset
                return false;
            }
            if (pFrame)
                break;
        }
        tBuffer.Erase(tBuffer.begin(), tBuffer.begin() + nRead);
        nRead = 0;
        return true;
    }
};
struct IOwner
{
    virtual bool IsOpen();
};
struct Connection
{
    char a00[0x80];
    Weak<IOwner> tOwner;                    // 0x80
    char a90[0x20];
    Reader* pReader;                        // 0xB0

    bool OnData(const unsigned char* pData, unsigned long long nSize);
};

// Bytes came in: reads the frames in them. Returns whether to go on.
// 0x00000001413AB650
bool Connection::OnData(const unsigned char* pData, unsigned long long nSize)
{
    const bool bRead = pReader->Feed(pData, nSize);
    const Shared<IOwner> tKeep = tOwner.Lock();
    bool bResult = false;
    if (tKeep.pObject->IsOpen())
        bResult = bRead;
    return bResult;
}
