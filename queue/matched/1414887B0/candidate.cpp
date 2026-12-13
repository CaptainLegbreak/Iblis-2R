// A copy constructor: the vtable, four flag bytes, a value, the member at +0x18 through its own copy constructor, then a last value.
extern void* g_000000014181BBB0[];   // 0x000000014181BBB0

struct Member_1414887B0
{
    unsigned char aBytes[0x18];
};

void sub_0000000141441890(Member_1414887B0* pDest, const Member_1414887B0* pSource);   // 0x0000000141441890

struct Object_1414887B0
{
    const void* pVTable;
    unsigned char nFlag8;                   // 0x08
    unsigned char nFlag9;                   // 0x09
    unsigned char nFlagA;                   // 0x0A
    unsigned char nFlagB;                   // 0x0B
    long long n10;                          // 0x10
    Member_1414887B0 tMember;               // 0x18
    long long n30;                          // 0x30
};

// 0x00000001414887B0
Object_1414887B0* sub_00000001414887B0(Object_1414887B0* pObject, const Object_1414887B0* pSource)
{
    pObject->pVTable = (const void*)g_000000014181BBB0;
    pObject->nFlag8 = pSource->nFlag8;
    pObject->nFlag9 = pSource->nFlag9;
    pObject->nFlagA = pSource->nFlagA;
    pObject->nFlagB = pSource->nFlagB;
    pObject->n10 = pSource->n10;
    sub_0000000141441890(&pObject->tMember, &pSource->tMember);
    pObject->n30 = pSource->n30;
    return pObject;
}
