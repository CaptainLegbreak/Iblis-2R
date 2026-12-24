// iblis: std:c++17
#include <atomic>
#include <new>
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

extern "C" unsigned long long strlen(const char*);
#pragma intrinsic(strlen)
struct String_14081BDD0
{
    char aText[0x20];                       // 0x00
};
struct SockAddr_14081BDD0;
String_14081BDD0* sub_000000014081BDD0(String_14081BDD0* pOut, void* pUnused, const SockAddr_14081BDD0* pAddr);   // 0x000000014081BDD0
struct Text_141340460;
struct Queue_141340460
{
    void Push(const Text_141340460& tText);   // 0x0000000141340460
};
// An address in words, and what was read out of them.
struct Address
{
    char a00[0x38];

    Address();
    Address(const Address& other);
};
Address sub_0000000141345E80(const Text_1413A0190& tText);   // 0x0000000141345E80
struct Host;
struct Listener
{
    char a00[0x68];
    Queue_141340460 tFound;                 // 0x68

    void OnResolved(void* pUnused, const Text_1413A0190& tName, const SockAddr_14081BDD0* pAddress);
};
struct Host
{
    void* pVtbl;                            // 0x00
    Listener tListener;                     // 0x08

    void sub_0000000141341090(const Text_1413A0190& tName, Address tAddress);   // 0x0000000141341090
};

// A name was found: keeps it, and hands its address on when it has one.
// 0x0000000141340DE0
void Listener::OnResolved(void* pUnused, const Text_1413A0190& tName, const SockAddr_14081BDD0* pAddress)
{
    tFound.Push((const Text_141340460&)tName);
    if (pAddress)
    {
        char szWords[0x20];
        sub_000000014081BDD0((String_14081BDD0*)szWords, nullptr, pAddress);
        ((Host*)((char*)this - 8))->sub_0000000141341090(tName, sub_0000000141345E80(Text_1413A0190(szWords, *szWords ? strlen(szWords) : 0)));
    }
}
