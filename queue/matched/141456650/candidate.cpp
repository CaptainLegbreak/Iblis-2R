// 0x0000000141456650  lane 2r-djd1
// Under the object's exclusive lock, returns a copy of the list at +0x40 (empty when there is none yet).
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);

int sub_000000014144F570();   // 0x000000014144F570

struct List_141456650
{
    void* pFirst = nullptr;                     // 0x00
    void* pLast = nullptr;                      // 0x08
    void* pEnd = nullptr;                       // 0x10
};

struct Source_141456650;
void sub_00000001414575B0(Source_141456650* pSource, List_141456650* pOut);   // 0x00000001414575B0

struct Owner_141456650
{
    void* p00;                                  // 0x00
    void* pLock;                                // 0x08
    char pad10[0x30];
    char aSource[8];                            // 0x40
    void* pItems;                               // 0x48

    List_141456650 GetList();
};

// 0x0000000141456650
List_141456650 Owner_141456650::GetList()
{
    AcquireSRWLockExclusive(&pLock);
    List_141456650 tList;
    if (pItems)
    {
        if (sub_000000014144F570())
            sub_000000014144F570();
        sub_00000001414575B0(reinterpret_cast<Source_141456650*>(aSource), &tList);
    }
    ReleaseSRWLockExclusive(&pLock);
    return tList;
}
