// 0x0000000140CAFEC0  point both option lists at the entry named for the mode; true when either changed
#include <cstring>
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
};

struct Object_1406567F0
{
    char pad0000[0x3598];
    int nSelected;                          // 0x3598
};
struct Screen_1406562A0;
int sub_00000001406567F0(Object_1406567F0* p, const String_1400357E0* text); // 0x00000001406567F0
void sub_0000000140656890(Screen_1406562A0* pScreen, int nMode); // 0x0000000140656890
const char* sub_0000000140CABA70(int nMode); // 0x0000000140CABA70

struct Lists_140CAFEC0
{
    char pad00[0x10];
    Object_1406567F0* pFirst;               // 0x10
    Object_1406567F0* pSecond;              // 0x18
};

struct Panel_140CAFEC0
{
    char pad000[0x180];
    Lists_140CAFEC0* pLists;                // 0x180

    bool sub_0000000140CAFEC0(bool bMode);
};

inline bool Select_140CAFEC0(Object_1406567F0* pList, const char* szName)
{
    String_1400357E0 tName;
    tName.pData = const_cast<char*>(szName);
    tName.nSize = *szName ? strlen(szName) : 0;
    int nIndex = sub_00000001406567F0(pList, &tName);
    if (nIndex <= 0)
        nIndex = 0;
    return false;
}

// 0x0000000140CAFEC0
bool Panel_140CAFEC0::sub_0000000140CAFEC0(bool bMode)
{
    bool bChanged = false;
    {
        struct { Lists_140CAFEC0* v; } pLists = { this->pLists };
        Object_1406567F0* pList = pLists.v->pFirst;
        String_1400357E0 tName;
        const char* szName = sub_0000000140CABA70(bMode);
        tName.pData = const_cast<char*>(szName);
        unsigned long long nLength = *szName ? strlen(szName) : 0;
        tName.nSize = nLength;
        struct { int v; } nIndex = { sub_00000001406567F0(pList, &tName) };
        if (nIndex.v <= 0)
            nIndex.v = 0;
        if (nIndex.v != pLists.v->pFirst->nSelected)
        {
            sub_0000000140656890(reinterpret_cast<Screen_1406562A0*>(pLists.v->pFirst), nIndex.v);
            bChanged = true;
        }
    }
    {
        Lists_140CAFEC0* pLists = this->pLists;
        Object_1406567F0* pList = pLists->pSecond;
        String_1400357E0 tName;
        struct { const char* v; } szName = { sub_0000000140CABA70(bMode) };
        tName.pData = const_cast<char*>(szName.v);
        struct { unsigned long long v; } nLength = { *szName.v ? strlen(szName.v) : 0 };
        tName.nSize = nLength.v;
        int nIndex = sub_00000001406567F0(pList, &tName);
        if (nIndex <= 0)
            nIndex = 0;
        if (nIndex != pLists->pSecond->nSelected)
        {
            sub_0000000140656890(reinterpret_cast<Screen_1406562A0*>(pLists->pSecond), nIndex);
            return true;
        }
    }
    return bChanged;
}
