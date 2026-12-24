// A copy constructor: the vtable, four flag bytes, a value, the member at +0x18 through its own copy constructor, then a last value.
extern void* g_000000014172EF40[];   // 0x000000014172EF40

struct Member_1413FA160
{
    unsigned char aBytes[0x18];
};

void sub_00000001413B3250(Member_1413FA160* pDest, const Member_1413FA160* pSource);   // 0x00000001413B3250

struct Object_1413FA160
{
    const void* pVTable;
    unsigned char nFlag8;                   // 0x08
    unsigned char nFlag9;                   // 0x09
    unsigned char nFlagA;                   // 0x0A
    unsigned char nFlagB;                   // 0x0B
    long long n10;                          // 0x10
    Member_1413FA160 tMember;               // 0x18
    long long n30;                          // 0x30
};

// 0x00000001413FA160
Object_1413FA160* sub_00000001413FA160(Object_1413FA160* pObject, const Object_1413FA160* pSource)
{
    pObject->pVTable = (const void*)g_000000014172EF40;
    pObject->nFlag8 = pSource->nFlag8;
    pObject->nFlag9 = pSource->nFlag9;
    pObject->nFlagA = pSource->nFlagA;
    pObject->nFlagB = pSource->nFlagB;
    pObject->n10 = pSource->n10;
    sub_00000001413B3250(&pObject->tMember, &pSource->tMember);
    pObject->n30 = pSource->n30;
    return pObject;
}
