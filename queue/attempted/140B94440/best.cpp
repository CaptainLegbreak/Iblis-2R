// iblis: std:c++17
// 0x0000000140B94440  append one object per registered entry (its name and owner) to pOut, under the manager's lock
#include <new>
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* p);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* p);

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct StringArg_140B8A9E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    StringArg_140B8A9E0(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), pText, nLength);
    }
    StringArg_140B8A9E0(StringArg_140B8A9E0&& o) = delete;
    ~StringArg_140B8A9E0();
};

struct Object_140B8A9E0
{
    char aData[0x228];
    Object_140B8A9E0(StringArg_140B8A9E0 tSource, void* pOwner);   // 0x0000000140B8A9E0
};

struct Array_140BC8B30
{
    Object_140B8A9E0* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10 (top bit: not owned)
    void Reserve(unsigned long long nWanted);   // 0x0000000140BC8B30
};

struct Name_140B94440
{
    const char* pText;
    unsigned long long nLength;
};
struct Entry_140B94440
{
    char pad00[0x18];
    void* pOwner;                           // 0x18
    Name_140B94440* pName;                  // 0x20
    char pad28[0x38 - 0x28];
};
struct Manager_140B94440
{
    char pad00[0x78];
    Entry_140B94440* pEntries;              // 0x78
    unsigned long long nEntries;            // 0x80
    char pad88[0x90 - 0x88];
    _RTL_CRITICAL_SECTION* tLockPlaceholder;
};
Manager_140B94440* sub_0000000140B9EE60(void* p);   // 0x0000000140B9EE60

struct Owner_140B94440
{
    char pad00[0x28];
    void* p28;                              // 0x28
};

// 0x0000000140B94440
void sub_0000000140B94440(Owner_140B94440* pThis, Array_140BC8B30* pOut)
{
    if (!pThis->p28)
        return;
    Manager_140B94440* pManager = sub_0000000140B9EE60(pThis->p28);
    _RTL_CRITICAL_SECTION* pLock = reinterpret_cast<_RTL_CRITICAL_SECTION*>(reinterpret_cast<char*>(pManager) + 0x90);
    EnterCriticalSection(pLock);
    for (Entry_140B94440* pEntry = pManager->pEntries, *pEnd = pEntry + pManager->nEntries; pEntry != pEnd; ++pEntry)
    {
        void* pOwner = pEntry->pOwner;
        Name_140B94440* pName = pEntry->pName;
        if (pOut->nSize == (pOut->nCapacity & 0x7FFFFFFFFFFFFFFFull))
            pOut->Reserve(pOut->nSize + 1);
        new (&pOut->pData[pOut->nSize]) Object_140B8A9E0(StringArg_140B8A9E0(pName->pText, pName->nLength), pOwner);
        ++pOut->nSize;
    }
    LeaveCriticalSection(pLock);
}
