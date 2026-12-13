struct Unit;
void* sub_00000001400DD730(unsigned char nType, int nId);   // 0x00000001400DD730
// iblis: differs the first argument is the object's type byte here (movzx into ecx), not a context pointer
struct Unit_14006EC60;
Unit* sub_000000014006EC60(Unit_14006EC60* pUnit);   // 0x000000014006EC60
int sub_00000001402D8770(void* pObject, void* pData, void* pArg);   // 0x00000001402D8770

struct Object_1401257E0
{
    char pad000[0x04];
    int nId;                                       // 0x004
    char pad008[0x1B5];
    unsigned char nType;                           // 0x1BD
};

// Returns 1 when the object has no record or the check reports something other than 0 or 1; else 0.
// 0x00000001401257E0
int sub_00000001401257E0(Object_1401257E0* pObject, void* pArg)
{
    unsigned char nType;
    int nId;
    if (!pObject)
    {
        nType = 0;
        nId = -1;
    }
    else
    {
        nType = pObject->nType;
        nId = pObject->nId;
    }
    if (!sub_00000001400DD730(nType, nId))
        return 1;
    Unit* pData = sub_000000014006EC60(reinterpret_cast<Unit_14006EC60*>(pObject));
    switch (sub_00000001402D8770(pObject, pData, pArg))
    {
    case 0:
    case 1:
        return 0;
    default:
        return 1;
    }
}
