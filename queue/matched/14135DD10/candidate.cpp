// iblis: std:c++17
#include <string.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_14135DD10
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    String_14135DD10(const char* pText)
    {
        sub_000000014005CDA0((String_140035890*)this, pText, *pText ? strlen(pText) : 0);
    }
    ~String_14135DD10()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Lock_14135DD10
{
    virtual void Slot0();
    virtual void Lock(int nMode);
    virtual void Unlock();
};
struct Guard_14135DD10
{
    Lock_14135DD10* pLock;

    Guard_14135DD10(Lock_14135DD10* p) : pLock(p) { pLock->Lock(0); }
    ~Guard_14135DD10() { pLock->Unlock(); }
};
struct Sink_14135DD10
{
    virtual void Set(const String_14135DD10& tFirst, const String_14135DD10& tSecond);
};
struct Owner_14135DD10
{
    void* pVtbl;                                // 0x00
    Sink_14135DD10* pSink;                      // 0x08
    Lock_14135DD10* pLock;                      // 0x10

    void Set(const char* szFirst, const char* szSecond);
};

// Passes the pair of texts on to the sink under the lock; does nothing when either is missing.
// 0x000000014135DD10
void Owner_14135DD10::Set(const char* szFirst, const char* szSecond)
{
    Guard_14135DD10 tGuard(pLock);
    if (szFirst && szSecond)
        pSink->Set(szSecond, szFirst);
}
