struct Unit;
void* sub_00000001400C5F30(unsigned char nType, int nId);   // 0x00000001400C5F30
// iblis: differs the first argument is the object's type byte here (movzx into ecx), not a context pointer
struct Unit_140067500;
Unit* sub_0000000140067500(Unit_140067500* pUnit);   // 0x0000000140067500
int sub_0000000140290A90(void* pObject, void* pData, void* pArg);   // 0x0000000140290A90

struct Object_140104A60
{
    char pad000[0x04];
    int nId;                                       // 0x004
    char pad008[0x1B5];
    unsigned char nType;                           // 0x1BD
};

// Returns 1 when the object has no record or the check reports something other than 0 or 1; else 0.
// 0x0000000140104A60
int sub_0000000140104A60(Object_140104A60* pObject, void* pArg)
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
    if (!sub_00000001400C5F30(nType, nId))
        return 1;
    Unit* pData = sub_0000000140067500(reinterpret_cast<Unit_140067500*>(pObject));
    switch (sub_0000000140290A90(pObject, pData, pArg))
    {
    case 0:
    case 1:
        return 0;
    default:
        return 1;
    }
}
