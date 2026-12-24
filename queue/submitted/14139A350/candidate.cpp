// iblis: std:c++17
extern "C" unsigned long long strlen(const char*);
#pragma intrinsic(strlen)
extern "C" __declspec(dllimport) unsigned long __stdcall ntohl(unsigned long nValue);
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
int sub_000000014081CA30(char* szBuffer, const char* szFormat, ...);   // 0x000000014081CA30

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct TextView_14131BB40
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    TextView_14131BB40(const char* szText, unsigned long long nLength) { sub_000000014005CDA0((String_140035890*)this, szText, nLength); }
    ~TextView_14131BB40()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
struct String_14139ABB0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char szLocal[0x10];                     // 0x18

    String_14139ABB0(const char* szText, unsigned long long nLength) { sub_000000014005CDA0((String_140035890*)this, szText, nLength); }
    String_14139ABB0(const String_14139ABB0& t) { sub_000000014005CDA0((String_140035890*)this, t.pData, t.nSize); }
    ~String_14139ABB0()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
// A host and port.
struct Address_141346120
{
    int nKind;                              // 0x00
    TextView_14131BB40 tHost;               // 0x08
    int n30;                                // 0x30
    unsigned short nPort;                   // 0x34
};
Address_141346120 sub_0000000141346120(const TextView_14131BB40* pText);   // 0x0000000141346120

struct Address_14081C6F0;
bool sub_000000014081C6F0(const Address_14081C6F0* pAddress);   // 0x000000014081C6F0
struct Value_14139A350
{
    union
    {
        unsigned int nIPv4;                 // 0x00
        unsigned long long a[2];
    };
    int nKind;                              // 0x10

    void Normalize();   // 0x000000014081C620
    unsigned int IPv4() const { return nKind == 0 ? 0 : nIPv4; }
    void Print(char* szOut)
    {
        Normalize();
        const unsigned int n = ntohl(IPv4());
        sub_000000014081CA30(szOut, "%d.%d.%d.%d", n >> 24, (n >> 16) & 0xFF, (n >> 8) & 0xFF, n & 0xFF);
    }
};
// A network card of this computer.
struct Card_14139A350
{
    String_14139ABB0 tName;                 // 0x00
    Value_14139A350 tAddress;               // 0x28
};
struct Entry_14139AE10;
void sub_000000014139AE10(Entry_14139AE10* pFirst, Entry_14139AE10* pLast);   // 0x000000014139AE10
struct Cards_14139A350
{
    Card_14139A350* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Card_14139A350* begin() const { return pData; }
    Card_14139A350* end() const { return pData + nSize; }
    ~Cards_14139A350()
    {
        sub_000000014139AE10(reinterpret_cast<Entry_14139AE10*>(pData), reinterpret_cast<Entry_14139AE10*>(pData + nSize));
        if (!bNotOwned)
        {
            Card_14139A350* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
// The noalias is not original: it says what the linker knew, that this function keeps no pointer to the list it fills.
__declspec(noalias) Cards_14139A350 sub_000000014139A590();   // 0x000000014139A590

struct Entry_14139ABB0
{
    String_14139ABB0 tName;                 // 0x00
    Address_141346120 tAddress;             // 0x28
    String_14139ABB0 tText;                 // 0x60
};
struct Vector_14139ABB0
{
    Entry_14139ABB0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    Vector_14139ABB0() : pData(nullptr), nSize(0), nCapacity(0) {}
    ~Vector_14139ABB0();
    void PushBack(const Entry_14139ABB0& tValue);   // 0x000000014139ABB0
};
inline TextView_14131BB40 ToText_14139A350(Value_14139A350& tAddress)
{
    char szBuffer[64];
    tAddress.Print(szBuffer);
    return TextView_14131BB40(szBuffer, szBuffer[0] ? strlen(szBuffer) : 0);
}

inline Address_141346120 ToAddress_14139A350(Value_14139A350& tAddress)
{
    return sub_0000000141346120(&static_cast<const TextView_14131BB40&>(ToText_14139A350(tAddress)));
}
// The computer's own addresses, without the loopback ones.
// 0x000000014139A350
Vector_14139ABB0 sub_000000014139A350()
{
    Vector_14139ABB0 tResult;
    Cards_14139A350 tCards = sub_000000014139A590();
    for (Card_14139A350& tCard : tCards)
    {
        if (!sub_000000014081C6F0(reinterpret_cast<const Address_14081C6F0*>(&tCard.tAddress)))
            tResult.PushBack(Entry_14139ABB0{tCard.tName, ToAddress_14139A350(tCard.tAddress), String_14139ABB0("", 0)});
    }
    return tResult;
}
