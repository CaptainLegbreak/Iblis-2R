// 0x0000000140D32D20  point both option lists at the entry named for the mode; true when either changed
#include <cstring>
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
};

struct Object_1406C60D0
{
    char pad0000[0x3598];
    int nSelected;                          // 0x3598
};
struct Screen_1406C5B80;
int sub_00000001406C60D0(Object_1406C60D0* p, const String_140035890* text); // 0x00000001406C60D0
void sub_00000001406C6170(Screen_1406C5B80* pScreen, int nMode); // 0x00000001406C6170
const char* sub_0000000140D2E8C0(int nMode); // 0x0000000140D2E8C0

struct Lists_140D32D20
{
    char pad00[0x10];
    Object_1406C60D0* pFirst;               // 0x10
    Object_1406C60D0* pSecond;              // 0x18
};

struct Panel_140D32D20
{
    char pad000[0x180];
    Lists_140D32D20* pLists;                // 0x180

    bool sub_0000000140D32D20(bool bMode);
};

inline bool Select_140D32D20(Object_1406C60D0* pList, const char* szName)
{
    String_140035890 tName;
    tName.pData = const_cast<char*>(szName);
    tName.nSize = *szName ? strlen(szName) : 0;
    int nIndex = sub_00000001406C60D0(pList, &tName);
    if (nIndex <= 0)
        nIndex = 0;
    return false;
}

// 0x0000000140D32D20
bool Panel_140D32D20::sub_0000000140D32D20(bool bMode)
{
    bool bChanged = false;
    {
        struct { Lists_140D32D20* v; } pLists = { this->pLists };
        Object_1406C60D0* pList = pLists.v->pFirst;
        String_140035890 tName;
        const char* szName = sub_0000000140D2E8C0(bMode);
        tName.pData = const_cast<char*>(szName);
        unsigned long long nLength = *szName ? strlen(szName) : 0;
        tName.nSize = nLength;
        struct { int v; } nIndex = { sub_00000001406C60D0(pList, &tName) };
        if (nIndex.v <= 0)
            nIndex.v = 0;
        if (nIndex.v != pLists.v->pFirst->nSelected)
        {
            sub_00000001406C6170(reinterpret_cast<Screen_1406C5B80*>(pLists.v->pFirst), nIndex.v);
            bChanged = true;
        }
    }
    {
        Lists_140D32D20* pLists = this->pLists;
        Object_1406C60D0* pList = pLists->pSecond;
        String_140035890 tName;
        struct { const char* v; } szName = { sub_0000000140D2E8C0(bMode) };
        tName.pData = const_cast<char*>(szName.v);
        struct { unsigned long long v; } nLength = { *szName.v ? strlen(szName.v) : 0 };
        tName.nSize = nLength.v;
        int nIndex = sub_00000001406C60D0(pList, &tName);
        if (nIndex <= 0)
            nIndex = 0;
        if (nIndex != pLists->pSecond->nSelected)
        {
            sub_00000001406C6170(reinterpret_cast<Screen_1406C5B80*>(pLists->pSecond), nIndex);
            return true;
        }
    }
    return bChanged;
}
