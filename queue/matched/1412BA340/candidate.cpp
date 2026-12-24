// iblis: std:c++17
#include <atomic>
#include <new>
// A string with its own storage.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    static void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_141311330
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_141311330() : pData(aBuffer), nCapacity(15), bNotOwned(1) { nSize = 0; pData[0] = 0; }
    __forceinline Text_141311330(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Text_141311330(const Text_141311330& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    ~Text_141311330()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
};

extern "C" unsigned long long strlen(const char*);
#pragma intrinsic(strlen)
struct String_1407AACB0
{
    char aText[0x20];                       // 0x00
};
struct SockAddr_1407AACB0;
String_1407AACB0* sub_00000001407AACB0(String_1407AACB0* pOut, void* pUnused, const SockAddr_1407AACB0* pAddr);   // 0x00000001407AACB0
struct Text_1412B99C0;
struct Queue_1412B99C0
{
    void Push(const Text_1412B99C0& tText);   // 0x00000001412B99C0
};
// An address in words, and what was read out of them.
struct Address
{
    char a00[0x38];

    Address();
    Address(const Address& other);
};
Address sub_00000001412BF210(const Text_141311330& tText);   // 0x00000001412BF210
struct Host;
struct Listener
{
    char a00[0x68];
    Queue_1412B99C0 tFound;                 // 0x68

    void OnResolved(void* pUnused, const Text_141311330& tName, const SockAddr_1407AACB0* pAddress);
};
struct Host
{
    void* pVtbl;                            // 0x00
    Listener tListener;                     // 0x08

    void sub_00000001412BA5F0(const Text_141311330& tName, Address tAddress);   // 0x00000001412BA5F0
};

// A name was found: keeps it, and hands its address on when it has one.
// 0x00000001412BA340
void Listener::OnResolved(void* pUnused, const Text_141311330& tName, const SockAddr_1407AACB0* pAddress)
{
    tFound.Push((const Text_1412B99C0&)tName);
    if (pAddress)
    {
        char szWords[0x20];
        sub_00000001407AACB0((String_1407AACB0*)szWords, nullptr, pAddress);
        ((Host*)((char*)this - 8))->sub_00000001412BA5F0(tName, sub_00000001412BF210(Text_141311330(szWords, *szWords ? strlen(szWords) : 0)));
    }
}
