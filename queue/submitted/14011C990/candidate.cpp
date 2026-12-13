extern "C" float __cdecl ceilf(float fValue);   // 0x00000001415A72F8
#pragma function(ceilf)

struct sub_000000014011C990_Data
{
    char pad0[0x14];
    float fValue;
};

struct sub_000000014011C990_Obj
{
    int nType;
    char pad4[0xC];
    sub_000000014011C990_Data* pData;
};

void sub_00000001401300B0(sub_000000014011C990_Obj* pObject, float fValue);   // 0x00000001401300B0
// iblis: differs this caller only knows the type and data fields of the object

// 0x000000014011C990
void sub_000000014011C990(sub_000000014011C990_Obj* pObject, float fValue)
{
    if (pObject && pObject->nType == 3 && pObject->pData && (int)ceilf(pObject->pData->fValue / 40.0f) < 100)
        pObject->pData->fValue = 20000.0f;
    sub_00000001401300B0(pObject, fValue);
}
