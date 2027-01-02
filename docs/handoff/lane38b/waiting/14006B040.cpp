// iblis: std:c++17
#include "D2Assert.h"
#include <cstring>
#include <new>

struct Path_14006B040
{
    char aUnk00[0x80];
    void* p80;                              // 0x80
};
struct Unit_14006B040
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int dwUnitId;                  // 0x008
    char aUnk00C[0x38 - 0x0C];
    Path_14006B040* pPath;                  // 0x038
    char aUnk040[0x1BD - 0x40];
    unsigned char n1BD;                     // 0x1BD
};
struct Unit;
struct Unit_14023AB20;

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);       // 0x20
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

// Blizzard's string: the capacity's top bit is set while the text is in aBuffer.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    __forceinline String_1400357E0(const char* szText) { sub_000000014005CDB0(this, szText, *szText ? strlen(szText) : 0); }
    __forceinline String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    __forceinline ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* const pText = pData;
            sub_0000000140B3AC60()->Free(pText);
        }
    }
};
// A text that may be missing.
struct OptionalString_14006B040
{
    alignas(8) char aStorage[sizeof(String_1400357E0)];   // 0x00
    bool bHas;                              // 0x28

    __forceinline String_1400357E0& Text() { return *(String_1400357E0*)aStorage; }
    __forceinline const String_1400357E0& Text() const { return *(const String_1400357E0*)aStorage; }
    __forceinline OptionalString_14006B040() : bHas(false) {}
    __forceinline OptionalString_14006B040(const String_1400357E0& t) : bHas(true) { new (aStorage) String_1400357E0(t); }
    OptionalString_14006B040(const OptionalString_14006B040&);
    __forceinline ~OptionalString_14006B040()
    {
        if (bHas)
            Text().~String_1400357E0();
    }
};

__declspec(noalias) unsigned long long sub_000000014005F960(unsigned long long pData, unsigned long long nSize);   // 0x000000014005F960
// iblis: differs the original was built knowing that this function only reads the text; noalias says the same, and only when the address isn't a pointer
struct String_140C2E2D0;
struct Node_140C2E2D0;
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60

// Texts by name.
struct Node_14006B040
{
    Node_14006B040* pNext;                  // 0x00
    String_1400357E0 tKey;                  // 0x08
    String_1400357E0 tValue;                // 0x30
};
struct Map_140084B00;
void sub_0000000140084B00(Map_140084B00* pMap);   // 0x0000000140084B00
struct TextMap_14006B040
{
    unsigned long long nBuckets;            // 0x00
    Node_14006B040** ppBuckets;             // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoadFactor;                   // 0x18

    TextMap_14006B040(const TextMap_14006B040&);
    __forceinline ~TextMap_14006B040() { sub_0000000140084B00((Map_140084B00*)this); }
    __forceinline const Node_14006B040* Find(const String_1400357E0& tName) const
    {
        Node_14006B040** const ppList = ppBuckets;
        if (!ppList)
            return nullptr;
        const unsigned long long nHash = sub_000000014005F960((unsigned long long)tName.pData, tName.nSize);
        const unsigned long long nIndex = nHash & (nBuckets - 1);
        // The search never reads its first argument and the original doesn't set it, so its value isn't shown there. Passed is the whole hash:
        // the original still keeps it at the call (it is masked in the count's register), and with 0 or the bucket's number that one instruction differs.
        return *(Node_14006B040**)sub_0000000140064A60(nHash, (Node_140C2E2D0**)&ppList[nIndex], (const String_140C2E2D0*)&tName);
    }
};
// Loads the chosen profiles, each under its character's name.
TextMap_14006B040 sub_00000001400822F0();   // 0x00000001400822F0

struct Registry_1400BD800;
Registry_1400BD800* sub_00000001400BD800();   // 0x00000001400BD800
struct Owner_1400C0100
{
    void ResetSettings(unsigned int nIndex);   // 0x00000001400C0100
    void sub_00000001400BFCF0(unsigned int nIndex);   // 0x00000001400BFCF0
};
void sub_00000001400910A0();   // 0x00000001400910A0
void sub_0000000140091360();   // 0x0000000140091360

Unit* sub_000000014006B290(unsigned int nPlace);   // 0x000000014006B290
void* sub_000000014023AB20(Unit_14023AB20* pUnit);   // 0x000000014023AB20

struct Map_14011A2A0;
void* sub_000000014011A2A0(Map_14011A2A0* pMap, const String_140C2E2D0* pName);   // 0x000000014011A2A0
void* sub_000000014011A940();   // 0x000000014011A940
struct Profiles_14006B040
{
    char aMap[0x20];                        // 0x00
    String_1400357E0 tChosen;               // 0x20
};

#pragma pack(push, 1)
// What is kept of each local player.
struct LocalPlayer_14006B040
{
    unsigned char nClass;                   // 0x00
    unsigned char n01;                      // 0x01
    char aUnk02[0x3F - 0x02];
};
#pragma pack(pop)
extern LocalPlayer_14006B040 g_0000000141D2227D[8];   // 0x0000000141D2227D
// iblis: differs a table of eight records of 63 bytes starts here; the other unit reads the first byte alone
extern unsigned int g_0000000141C79000[8];   // 0x0000000141C79000
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern int g_0000000141DD2374;   // 0x0000000141DD2374
extern const char g_debug[];   // 0x0000000141568C30

// The profile last chosen for a character, when one is saved.
__forceinline OptionalString_14006B040 FindChosen(const char* szName)
{
    const String_1400357E0 tName(szName);
    const TextMap_14006B040 tSaved = sub_00000001400822F0();
    if (const Node_14006B040* const pNode = tSaved.Find(tName))
        return OptionalString_14006B040(pNode->tValue);
    return OptionalString_14006B040();
}

// Makes a unit the current local player: notes its number and class, and picks the profile saved under its name.
// 0x000000014006B040
void sub_000000014006B040(Unit_14006B040* pUnit)
{
    const unsigned int nPlace = g_PlayerIndex;
    if (sub_000000014006B290(nPlace))
    {
        sub_0000000140091360();
        ((Owner_1400C0100*)sub_00000001400BD800())->ResetSettings(nPlace);
    }
    if (!pUnit)
        return;
    g_0000000141C79000[nPlace] = pUnit->dwUnitId;
    D2_ASSERT(pUnit->dwUnitType != 5);
    if (pUnit->pPath)
        pUnit->pPath->p80 = nullptr;
    const int nClass = pUnit->dwClassId;
    const unsigned char n1BD = pUnit->n1BD;
    g_0000000141DD2374 = 0;
    g_0000000141D2227D[nPlace].nClass = (unsigned char)nClass;
    g_0000000141D2227D[nPlace].n01 = n1BD;
    const char* const szName = (const char*)sub_000000014023AB20((Unit_14023AB20*)pUnit);
    Profiles_14006B040* const pProfiles = (Profiles_14006B040*)sub_000000014011A940();
    {
        const OptionalString_14006B040 tChosen = FindChosen(szName);
        if (tChosen.bHas)
        {
            if (sub_000000014011A2A0((Map_14011A2A0*)pProfiles, (const String_140C2E2D0*)&tChosen.Text()))
                pProfiles->tChosen.assign(tChosen.Text().pData, tChosen.Text().nSize);
        }
        else
        {
            pProfiles->tChosen.assign(g_debug, 0);
        }
    }
    sub_00000001400910A0();
    ((Owner_1400C0100*)sub_00000001400BD800())->sub_00000001400BFCF0(nPlace);
}
