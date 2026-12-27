#include <intrin.h>
// Calls the visitor for every module loaded in the process, straight from the loader's own list, so that it works
// inside an error handler. Stops when the visitor returns false.

struct ListEntry_140B728D0
{
    ListEntry_140B728D0* pNext;             // 0x00
    ListEntry_140B728D0* pPrevious;         // 0x08
};

struct LoaderData_140B728D0
{
    char _unk0x00[0x20];
    ListEntry_140B728D0 modules;            // 0x20
};

struct ProcessBlock_140B728D0
{
    char _unk0x00[0x18];
    LoaderData_140B728D0* pLoaderData;      // 0x18
};

struct ThreadBlock_140B728D0
{
    char _unk0x00[0x60];
    ProcessBlock_140B728D0* pProcessBlock;  // 0x60
};

struct Module_140B728D0
{
    char _unk0x00[0x10];
    ListEntry_140B728D0 entry;              // 0x10
    char _unk0x20[0x10];
    void* pBase;                            // 0x30
    char _unk0x38[0x10];
    unsigned short nNameBytes;              // 0x48
    char _unk0x4A[0x6];
    const wchar_t* szName;                  // 0x50
};

extern "C" __declspec(dllimport) void* __stdcall GetModuleHandleW(const wchar_t* szName);

bool ERRORMANAGER_VisitModule(void* pUnused, void* pContext, void* pBase, const wchar_t* wszName, int nLength);   // 0x0000000140B72780

inline ThreadBlock_140B728D0* GetThreadBlock()
{
    return (ThreadBlock_140B728D0*)__readgsqword(0x30);
}

// 0x0000000140B728D0
bool ERRORMANAGER_EnumModulesLdr(void* pUnused, void* pContext)
{
    if (!GetModuleHandleW(L"ntdll.dll"))
        return false;
    __try
    {
        const ProcessBlock_140B728D0* pBlock = GetThreadBlock()->pProcessBlock;
        ListEntry_140B728D0* pHead = &pBlock->pLoaderData->modules;
        for (ListEntry_140B728D0* pEntry = pHead->pNext; pEntry != pHead; pEntry = pEntry->pNext)
        {
            const Module_140B728D0* pModule = (const Module_140B728D0*)((char*)pEntry - 0x10);
            if (!ERRORMANAGER_VisitModule(nullptr, pContext, pModule->pBase, pModule->szName, pModule->nNameBytes))
                break;
        }
    }
    __except (1)
    {
    }
    return true;
}
