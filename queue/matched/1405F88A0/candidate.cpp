// iblis: std:c++17
#include <cstring>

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

// Blizzard's string: the capacity's top bit is set while the text is in aBuffer.
struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[16];               // 0x18

    String_1400357E0(const char* szText)
    {
        sub_000000014005CDB0(this, szText, *szText ? strlen(szText) : 0);
    }
    // the destructor: frees the text it was given, unless it is the string's own buffer
    __forceinline void Release(char* pText)
    {
        if (!(nCapacity & 0x8000000000000000ull))
            sub_0000000140B3AC60()->Free(pText);
    }
};

// A node of the engine's string-keyed hash map; this map's nodes hold an enum value after the key.
struct Node_140C2E2D0;
struct EnumNode_1405F6E20
{
    EnumNode_1405F6E20* pNext;      // 0x00
    char aKey[0x28];                // 0x08
    int nValue;                     // 0x30
};

unsigned long long sub_000000014005F960(const void* pData, unsigned long long nSize);   // 0x000000014005F960
struct String_140C2E2D0;
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60

// The hash map from an enum's names to its values.
struct Map_140624210
{
    unsigned long long nBucketCount;    // 0x00
    Node_140C2E2D0** ppBuckets;         // 0x08
    unsigned long long nCount;          // 0x10

    // The node under tKey, or null.
    EnumNode_1405F6E20* Find(const String_1400357E0& tKey)
    {
        Node_140C2E2D0** ppFirst = ppBuckets;
        if (!ppFirst)
            return nullptr;
        unsigned long long nIndex = sub_000000014005F960(tKey.pData, tKey.nSize) & (nBucketCount - 1);
        return (EnumNode_1405F6E20*)*sub_0000000140064A60(nIndex, &ppFirst[nIndex], reinterpret_cast<const String_140C2E2D0*>(&tKey));
    }
    EnumNode_1405F6E20* End() { return nullptr; }
};
Map_140624210* sub_0000000140624210();   // 0x0000000140624210

struct StringView_1401A9400
{
    const char* pData;                          // 0x00
    unsigned long long nSize;                   // 0x08
};
// An enum's type object: finds a value by its name.
struct EnumType_1405F88A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual int GetValue(const char* szName);
};
void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
int sub_000000014009AA70(const char* szName);   // 0x000000014009AA70
void sub_00000001400F0180(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180

// Plays the sound with the given name: one of the ESOUND values, or else one from the sound table.
// 0x00000001405F88A0
void sub_00000001405F88A0(void* p)
{
    const StringView_1401A9400* pName = (const StringView_1401A9400*)p;
    int nSound = 0;
    EnumType_1405F88A0* pType = (EnumType_1405F88A0*)((long long)sub_00000001405F6130((const char*)("ESOUND")));
    const char* szName = pName->pData;
    Map_140624210* pMap = sub_0000000140624210();
    String_1400357E0 tKey(szName);
    char* pText = tKey.pData;
    EnumNode_1405F6E20* pNode = pMap->Find(tKey);
    tKey.Release(pText);
    if (pNode != sub_0000000140624210()->End())
        nSound = pType->GetValue(pName->pData);
    else if (pName->nSize)
        nSound = sub_000000014009AA70((const char*)((void*)pName->pData));
    sub_00000001400F0180(nSound, nullptr, nullptr, nullptr, false);
}
