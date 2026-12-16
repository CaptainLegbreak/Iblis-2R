// 0x00000001414E4C80  lane 2r-djd1
// Under the object's exclusive lock, returns a copy of the list at +0x40 (empty when there is none yet).
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);

int sub_00000001414DDBA0();   // 0x00000001414DDBA0

struct List_1414E4C80
{
    void* pFirst = nullptr;                     // 0x00
    void* pLast = nullptr;                      // 0x08
    void* pEnd = nullptr;                       // 0x10
};

struct Source_1414E4C80;
void sub_00000001414E5BE0(Source_1414E4C80* pSource, List_1414E4C80* pOut);   // 0x00000001414E5BE0

struct Owner_1414E4C80
{
    void* p00;                                  // 0x00
    void* pLock;                                // 0x08
    char pad10[0x30];
    char aSource[8];                            // 0x40
    void* pItems;                               // 0x48

    List_1414E4C80 GetList();
};

// 0x00000001414E4C80
List_1414E4C80 Owner_1414E4C80::GetList()
{
    AcquireSRWLockExclusive(&pLock);
    List_1414E4C80 tList;
    if (pItems)
    {
        if (sub_00000001414DDBA0())
            sub_00000001414DDBA0();
        sub_00000001414E5BE0(reinterpret_cast<Source_1414E4C80*>(aSource), &tList);
    }
    ReleaseSRWLockExclusive(&pLock);
    return tList;
}
