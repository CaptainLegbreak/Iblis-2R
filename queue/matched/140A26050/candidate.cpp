#include <malloc.h>
#include <string.h>

extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int nCodePage, unsigned long dwFlags, const char* szMulti, int nMulti, wchar_t* szWide, int nWide);

struct Table_140A36A60;
struct Entry_140A26050
{
    const wchar_t* szName;                      // 0x00
    void* pValue;                               // 0x08
};
struct EntryRef_140A26050
{
    Entry_140A26050* p;                         // 0x00
    void* pNode;                                // 0x08
    void* pBucket;                              // 0x10
    void* pTable;                               // 0x18
};
void sub_0000000140A36A60(Table_140A36A60* pTable, EntryRef_140A26050* pOut, const wchar_t** pszName);   // 0x0000000140A36A60

struct Modules_140A26050
{
    Table_140A36A60* pTable;                    // 0x00
};

// Finds what is stored under a name: widens the UTF-8 name on the stack and asks the table.
// 0x0000000140A26050
void* sub_0000000140A26050(Modules_140A26050* pThis, const char* szName)
{
    if (!szName)
        return nullptr;
    const unsigned long long nSize = (strlen(szName) + 1) * sizeof(wchar_t);
    wchar_t* szWide = (wchar_t*)_alloca(nSize);
    MultiByteToWideChar(65001, 0, szName, -1, szWide, 0x3FFFFFFF);
    const wchar_t* szKey = szWide;
    EntryRef_140A26050 tFound;
    sub_0000000140A36A60(pThis->pTable, &tFound, &szKey);
    return tFound.p->pValue;
}
