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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_1412D3070
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    String_1412D3070(const char* pText)
    {
        sub_000000014005CDB0((String_1400357E0*)this, pText, *pText ? strlen(pText) : 0);
    }
    ~String_1412D3070()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Lock_1412D3070
{
    virtual void Slot0();
    virtual void Lock(int nMode);
    virtual void Unlock();
};
struct Guard_1412D3070
{
    Lock_1412D3070* pLock;

    Guard_1412D3070(Lock_1412D3070* p) : pLock(p) { pLock->Lock(0); }
    ~Guard_1412D3070() { pLock->Unlock(); }
};
struct Sink_1412D3070
{
    virtual void Set(const String_1412D3070& tFirst, const String_1412D3070& tSecond);
};
struct Owner_1412D3070
{
    void* pVtbl;                                // 0x00
    Sink_1412D3070* pSink;                      // 0x08
    Lock_1412D3070* pLock;                      // 0x10

    void Set(const char* szFirst, const char* szSecond);
};

// Passes the pair of texts on to the sink under the lock; does nothing when either is missing.
// 0x00000001412D3070
void Owner_1412D3070::Set(const char* szFirst, const char* szSecond)
{
    Guard_1412D3070 tGuard(pLock);
    if (szFirst && szSecond)
        pSink->Set(szSecond, szFirst);
}
