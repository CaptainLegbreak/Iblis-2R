// iblis: std:c++17
#include <intrin.h>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    String_14007A040()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 15;
        bLocal = 1;
        *pData = 0;
    }
    ~String_14007A040()
    {
        if (!bLocal)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
    void MoveFrom(String_14007A040&& tOther);   // 0x000000014007A040
};

struct Address_13463A0
{
    unsigned int nType;                     // 0x00
    unsigned int nPad;                      // 0x04
    char* pName;                            // 0x08
    unsigned long long nNameSize;           // 0x10
    long long nNameCapacity;                // 0x18, top bit set when the storage is not owned
    char aName[16];                         // 0x20
    unsigned int nIp;                       // 0x30
    unsigned short nPort;                   // 0x34

    String_14007A040 sub_00000001412BF6B0() const;   // 0x00000001412BF6B0
    ~Address_13463A0()
    {
        if (nNameCapacity >= 0)
        {
            char* pOld = pName;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct RefCount_1404E9F00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Dispose();
    virtual void Destroy();
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    bool IncrefNz()
    {
        long nCount;
        do
        {
            nCount = *(volatile long*)&nUses;
            if (nCount == 0)
                return false;
        } while (_InterlockedCompareExchange(&nUses, nCount + 1, nCount) != nCount);
        return true;
    }
    void Release()
    {
        const long nLeftUses = _InterlockedDecrement(&nUses); if (nLeftUses == 0)
        {
            Dispose();
            long nOld = _InterlockedExchangeAdd(&nWeaks, -1); const long nLeft = nOld - 1;
            if (nLeft == 0)
                Destroy();
        }
    }
};

struct Socket_141318E90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual Address_13463A0 GetAddress();
};

struct WeakRef_141318E90
{
    Socket_141318E90* pObject;              // 0x00
    RefCount_1404E9F00* pRep;               // 0x08

    WeakRef_141318E90(const WeakRef_141318E90& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        if (pRep)
            _InterlockedExchangeAdd(&pRep->nWeaks, 1);
    }
};
struct Ref_141318E90
{
    Socket_141318E90* pObject;
    RefCount_1404E9F00* pRep;

    Ref_141318E90(const WeakRef_141318E90& tWeak) : pObject(nullptr), pRep(tWeak.pRep)
    {
        if (pRep && pRep->IncrefNz())
            pObject = tWeak.pObject;
        else
            pRep = nullptr;
    }
    ~Ref_141318E90()
    {
        if (pRep)
            pRep->Release();
    }
};

struct Object_141318E90
{
    String_14007A040 tName;                 // 0x00
    WeakRef_141318E90 tSocket;              // 0x28
    String_14007A040 tAddress;              // 0x38

    Object_141318E90(const WeakRef_141318E90& tSocketIn);
};

// Keeps a weak reference to the socket and, while it is alive, the text of its address.
// 0x0000000141318E90
Object_141318E90::Object_141318E90(const WeakRef_141318E90& tSocketIn) : tSocket(tSocketIn)
{
    Ref_141318E90 tRef(tSocket);
    if (tRef.pObject)
        tAddress.MoveFrom(tRef.pObject->GetAddress().sub_00000001412BF6B0());
}
