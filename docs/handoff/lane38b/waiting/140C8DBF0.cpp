// iblis: std:c++17
#include <cstring>
#include <intrin.h>

class RefCount_00000001407D5F40
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();                 // +0x10
    virtual void DeleteThis();              // +0x18

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};
// A shared reference to an object.
template <class T>
struct SharedPtr_140C8DBF0
{
    T* pObject;                             // 0x00
    RefCount_00000001407D5F40* pRefCount;   // 0x08

    SharedPtr_140C8DBF0(const SharedPtr_140C8DBF0& tOther);
    __forceinline ~SharedPtr_140C8DBF0()
    {
        RefCount_00000001407D5F40* const pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            const long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
    __forceinline T* operator->() const { return pObject; }
    __forceinline T* get() const { return pObject; }
    __forceinline operator bool() const { return pObject != nullptr; }
};

// A callable of 0x28 bytes: holds the object itself, or a pointer to it on the heap with the low bit set.
struct Callable_140C8DBF0
{
    struct Target
    {
        virtual void Slot0();
        virtual int Call(const int& nValue);    // +0x08
    };
    unsigned long long aWords[5];

    __forceinline Target* Get()
    {
        return (*(const unsigned char*)this & 1) ? (Target*)(aWords[0] & ~1ULL) : (Target*)this;
    }
    __forceinline int operator()(const int& nValue) { return Get()->Call(nValue); }
};

// A text with its small buffer.
struct String_140C2E2D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct Node_140C2E2D0;
__declspec(noalias) unsigned long long sub_000000014005F960(unsigned long long pData, unsigned long long nSize);   // 0x000000014005F960
// iblis: differs the original was built knowing that this function only reads the text; noalias says the same, and only when the address isn't a pointer
__declspec(noalias) Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, unsigned long long ppBucket, unsigned long long pKey);   // 0x0000000140064A60
// iblis: differs the original was built knowing that this search only reads the map and the key; noalias says the same, and only when the addresses aren't pointers

// A saved setting: its name, and its value as a number or a text.
struct Node_140C8DBF0
{
    Node_140C8DBF0* pNext;                  // 0x00
    char aKey[0x28];                        // 0x08
    int nValue;                             // 0x30
    bool bNumber;                           // 0x34
    const char* szText;                     // 0x38
    char aUnk40[0x20];                      // 0x40
    bool bText;                             // 0x60
};

struct Map_140C8DBF0
{
    unsigned long long nBuckets;            // 0x00
    Node_140C8DBF0** ppBuckets;             // 0x08

    __forceinline Node_140C8DBF0* Find(const String_140C2E2D0& tKey) const
    {
        Node_140C8DBF0** const ppList = ppBuckets;
        if (!ppList)
            return nullptr;
        const unsigned long long nHash = sub_000000014005F960((unsigned long long)tKey.pData, tKey.nSize);
        const unsigned long long nIndex = (nBuckets - 1) & nHash;
        // The search never reads its first argument and the original doesn't set it, so its value isn't shown there. Passed is the whole hash:
        // the original still keeps it at the call (it is masked in the count's register), and with 0 or the bucket's number that one instruction differs.
        return *(Node_140C8DBF0**)sub_0000000140064A60(nHash, (unsigned long long)&ppList[nIndex], (unsigned long long)&tKey);
    }
};

// The settings that were loaded, and whose they are.
struct Settings_140C8DBF0
{
    void* pUnk00;                           // 0x00
    void* pOwner;                           // 0x08
    Map_140C8DBF0 tValues;                  // 0x10
};

struct Option_140C8DBF0
{
    char aUnk00[8];                         // 0x00
    bool bText;                             // 0x08
    int nValue;                             // 0x0C
    char szText[0xC8 - 0x10];               // 0x10  at most 0x20 bytes are used
    Callable_140C8DBF0 tFinish;             // 0xC8
    Callable_140C8DBF0 tConvert;            // 0xF0
};
struct Panel_140C8DBF0;
struct Entry_140C8DBF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Refresh(Panel_140C8DBF0* pPanel);   // 0x18

    void* pUnk08;                           // 0x08
    Option_140C8DBF0* pOption;              // 0x10
    String_140C2E2D0 tName;                 // 0x18
};
struct EntryList_140C8DBF0
{
    Entry_140C8DBF0** ppEntries;            // 0x00
    unsigned long long nEntries;            // 0x08

    Entry_140C8DBF0** begin() const { return ppEntries; }
    Entry_140C8DBF0** end() const { return ppEntries + nEntries; }
};
struct Panel_140C8DBF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void* GetOwner();               // 0x58

    char aUnk08[0x180 - 0x08];              // 0x008
    EntryList_140C8DBF0 tEntries;           // 0x180
};

// Takes the loaded settings over into the options they name, when they belong to this panel's owner, and refreshes every entry.
// 0x0000000140C8DBF0
void sub_0000000140C8DBF0(Panel_140C8DBF0* pPanel, SharedPtr_140C8DBF0<Settings_140C8DBF0> pSettings)
{
    const Settings_140C8DBF0* const pLoaded = pSettings.get();
    if (pPanel && pLoaded && pPanel->GetOwner() == pLoaded->pOwner)
    {
        for (Entry_140C8DBF0* pEntry : pPanel->tEntries)
        {
            if (!pEntry)
                continue;
            Option_140C8DBF0* pOption = pEntry->pOption;
            if (!pOption)
                continue;
            const Node_140C8DBF0* pValue = pLoaded->tValues.Find(pEntry->tName);
            if (!pValue)
                continue;
            if (pOption->bText)
            {
                if (pValue->bText)
                {
                    const char* szText = pValue->szText;
                    const unsigned long long nFull = strlen(szText);
                    const unsigned long long nLength = nFull < 31 ? nFull : 31;
                    memcpy(pOption->szText, szText, nLength);
                    pOption->szText[nLength] = 0;
                }
            }
            else if (pValue->bNumber)
            {
                const int nValue = pValue->nValue;
                pOption->nValue = pOption->tFinish(pOption->tConvert(nValue));
            }
        }
        for (Entry_140C8DBF0* pEntry : pPanel->tEntries)
            pEntry->Refresh(pPanel);
    }
}
