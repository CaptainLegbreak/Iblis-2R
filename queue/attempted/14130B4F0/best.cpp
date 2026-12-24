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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
int sub_00000001407AB910(char* szBuffer, const char* szFormat, ...);   // 0x00000001407AB910

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct TextView_141295590
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    TextView_141295590(const char* szText, unsigned long long nLength) { sub_000000014005CDB0((String_1400357E0*)this, szText, nLength); }
    ~TextView_141295590()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
struct String_14130BD50
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char szLocal[0x10];                     // 0x18

    String_14130BD50(const char* szText, unsigned long long nLength) { sub_000000014005CDB0((String_1400357E0*)this, szText, nLength); }
    String_14130BD50(const String_14130BD50& t) { sub_000000014005CDB0((String_1400357E0*)this, t.pData, t.nSize); }
    ~String_14130BD50()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
// A host and port.
struct Address_1412BF430
{
    int nKind;                              // 0x00
    TextView_141295590 tHost;               // 0x08
    int n30;                                // 0x30
    unsigned short nPort;                   // 0x34
};
Address_1412BF430 sub_00000001412BF430(const TextView_141295590* pText);   // 0x00000001412BF430

struct Address_1407AB5D0;
bool sub_00000001407AB5D0(const Address_1407AB5D0* pAddress);   // 0x00000001407AB5D0
struct Value_14130B4F0
{
    union
    {
        unsigned int nIPv4;                 // 0x00
        unsigned long long a[2];
    };
    int nKind;                              // 0x10

    void Normalize();   // 0x00000001407AB500
    unsigned int IPv4() const { return nKind == 0 ? 0 : nIPv4; }
    void Print(char* szOut)
    {
        Normalize();
        const unsigned int n = ntohl(IPv4());
        sub_00000001407AB910(szOut, "%d.%d.%d.%d", n >> 24, (n >> 16) & 0xFF, (n >> 8) & 0xFF, n & 0xFF);
    }
};
// A network card of this computer.
struct Card_14130B4F0
{
    String_14130BD50 tName;                 // 0x00
    Value_14130B4F0 tAddress;               // 0x28
};
struct Entry_14130BFB0;
void sub_000000014130BFB0(Entry_14130BFB0* pFirst, Entry_14130BFB0* pLast);   // 0x000000014130BFB0
struct Cards_14130B4F0
{
    Card_14130B4F0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Card_14130B4F0* begin() const { return pData; }
    Card_14130B4F0* end() const { return pData + nSize; }
    ~Cards_14130B4F0()
    {
        sub_000000014130BFB0(reinterpret_cast<Entry_14130BFB0*>(pData), reinterpret_cast<Entry_14130BFB0*>(pData + nSize));
        if (!bNotOwned)
        {
            Card_14130B4F0* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
// The noalias is not original: it says what the linker knew, that this function keeps no pointer to the list it fills.
__declspec(noalias) Cards_14130B4F0 sub_000000014130B730();   // 0x000000014130B730

struct Entry_14130BD50
{
    String_14130BD50 tName;                 // 0x00
    Address_1412BF430 tAddress;             // 0x28
    String_14130BD50 tText;                 // 0x60
};
struct Vector_14130BD50
{
    Entry_14130BD50* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    Vector_14130BD50() : pData(nullptr), nSize(0), nCapacity(0) {}
    ~Vector_14130BD50();
    void PushBack(const Entry_14130BD50& tValue);   // 0x000000014130BD50
};
inline TextView_141295590 ToText_14130B4F0(Value_14130B4F0& tAddress)
{
    char szBuffer[64];
    tAddress.Print(szBuffer);
    return TextView_141295590(szBuffer, szBuffer[0] ? strlen(szBuffer) : 0);
}

inline Address_1412BF430 ToAddress_14130B4F0(Value_14130B4F0& tAddress)
{
    return sub_00000001412BF430(&static_cast<const TextView_141295590&>(ToText_14130B4F0(tAddress)));
}
// The computer's own addresses, without the loopback ones.
// 0x000000014130B4F0
Vector_14130BD50 sub_000000014130B4F0()
{
    Vector_14130BD50 tResult;
    Cards_14130B4F0 tCards = sub_000000014130B730();
    for (Card_14130B4F0& tCard : tCards)
    {
        if (!sub_00000001407AB5D0(reinterpret_cast<const Address_1407AB5D0*>(&tCard.tAddress)))
            tResult.PushBack(Entry_14130BD50{tCard.tName, ToAddress_14130B4F0(tCard.tAddress), String_14130BD50("", 0)});
    }
    return tResult;
}
