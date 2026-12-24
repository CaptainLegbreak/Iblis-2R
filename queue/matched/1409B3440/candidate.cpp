#include <malloc.h>
#include <string.h>

extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int nCodePage, unsigned long dwFlags, const char* szMulti, int nMulti, wchar_t* szWide, int nWide);

struct Table_1409C3D70;
struct Entry_1409B3440
{
    const wchar_t* szName;                      // 0x00
    void* pValue;                               // 0x08
};
struct EntryRef_1409B3440
{
    Entry_1409B3440* p;                         // 0x00
    void* pNode;                                // 0x08
    void* pBucket;                              // 0x10
    void* pTable;                               // 0x18
};
void sub_00000001409C3D70(Table_1409C3D70* pTable, EntryRef_1409B3440* pOut, const wchar_t** pszName);   // 0x00000001409C3D70

struct Modules_1409B3440
{
    Table_1409C3D70* pTable;                    // 0x00
};

// Finds what is stored under a name: widens the UTF-8 name on the stack and asks the table.
// 0x00000001409B3440
void* sub_00000001409B3440(Modules_1409B3440* pThis, const char* szName)
{
    if (!szName)
        return nullptr;
    const unsigned long long nSize = (strlen(szName) + 1) * sizeof(wchar_t);
    wchar_t* szWide = (wchar_t*)_alloca(nSize);
    MultiByteToWideChar(65001, 0, szName, -1, szWide, 0x3FFFFFFF);
    const wchar_t* szKey = szWide;
    EntryRef_1409B3440 tFound;
    sub_00000001409C3D70(pThis->pTable, &tFound, &szKey);
    return tFound.p->pValue;
}
