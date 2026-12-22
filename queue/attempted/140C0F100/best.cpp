// iblis: std:c++17
// 0x0000000140C0F100  append one object per registered entry (its name and owner) to pOut, under the manager's lock
#include <new>
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* p);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* p);

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct StringArg_140C057D0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    StringArg_140C057D0(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), pText, nLength);
    }
    StringArg_140C057D0(StringArg_140C057D0&& o) = delete;
    ~StringArg_140C057D0();
};

struct Object_140C057D0
{
    char aData[0x228];
    Object_140C057D0(StringArg_140C057D0 tSource, void* pOwner);   // 0x0000000140C057D0
};

struct Array_140C43F60
{
    Object_140C057D0* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10 (top bit: not owned)
    void Reserve(unsigned long long nWanted);   // 0x0000000140C43F60
};

struct Name_140C0F100
{
    const char* pText;
    unsigned long long nLength;
};
struct Entry_140C0F100
{
    char pad00[0x18];
    void* pOwner;                           // 0x18
    Name_140C0F100* pName;                  // 0x20
    char pad28[0x38 - 0x28];
};
struct Manager_140C0F100
{
    char pad00[0x78];
    Entry_140C0F100* pEntries;              // 0x78
    unsigned long long nEntries;            // 0x80
    char pad88[0x90 - 0x88];
    _RTL_CRITICAL_SECTION* tLockPlaceholder;
};
Manager_140C0F100* sub_0000000140C19B30(void* p);   // 0x0000000140C19B30

struct Owner_140C0F100
{
    char pad00[0x28];
    void* p28;                              // 0x28
};

// 0x0000000140C0F100
void sub_0000000140C0F100(Owner_140C0F100* pThis, Array_140C43F60* pOut)
{
    if (!pThis->p28)
        return;
    Manager_140C0F100* pManager = sub_0000000140C19B30(pThis->p28);
    _RTL_CRITICAL_SECTION* pLock = reinterpret_cast<_RTL_CRITICAL_SECTION*>(reinterpret_cast<char*>(pManager) + 0x90);
    EnterCriticalSection(pLock);
    for (Entry_140C0F100* pEntry = pManager->pEntries, *pEnd = pEntry + pManager->nEntries; pEntry != pEnd; ++pEntry)
    {
        void* pOwner = pEntry->pOwner;
        Name_140C0F100* pName = pEntry->pName;
        if (pOut->nSize == (pOut->nCapacity & 0x7FFFFFFFFFFFFFFFull))
            pOut->Reserve(pOut->nSize + 1);
        new (&pOut->pData[pOut->nSize]) Object_140C057D0(StringArg_140C057D0(pName->pText, pName->nLength), pOwner);
        ++pOut->nSize;
    }
    LeaveCriticalSection(pLock);
}
