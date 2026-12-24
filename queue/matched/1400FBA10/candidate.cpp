extern "C" float __cdecl ceilf(float fValue);   // 0x0000000141518C38
#pragma function(ceilf)

struct sub_00000001400FBA10_Data
{
    char pad0[0x14];
    float fValue;
};

struct sub_00000001400FBA10_Obj
{
    int nType;
    char pad4[0xC];
    sub_00000001400FBA10_Data* pData;
};

void sub_000000014010EBA0(sub_00000001400FBA10_Obj* pObject, float fValue);   // 0x000000014010EBA0
// iblis: differs this caller only knows the type and data fields of the object

// 0x00000001400FBA10
void sub_00000001400FBA10(sub_00000001400FBA10_Obj* pObject, float fValue)
{
    if (pObject && pObject->nType == 3 && pObject->pData && (int)ceilf(pObject->pData->fValue / 40.0f) < 100)
        pObject->pData->fValue = 20000.0f;
    sub_000000014010EBA0(pObject, fValue);
}
