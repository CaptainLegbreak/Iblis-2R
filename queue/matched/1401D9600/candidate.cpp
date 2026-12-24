
#include <cstring>

struct sub_00000001401D9600String
{
    void sub_00000001400648B0(const char* pData, unsigned long long nSize);   // 0x00000001400648B0
};

struct sub_00000001401D9600Strc
{
    char pad0[0x5F8];
    sub_00000001401D9600String name;
};

// 0x00000001401D9600
void sub_00000001401D9600(sub_00000001401D9600Strc* p, const char* szName)
{
    sub_00000001401D9600String* pName = &p->name;
    pName->sub_00000001400648B0(szName, *szName ? strlen(szName) : 0);
}
