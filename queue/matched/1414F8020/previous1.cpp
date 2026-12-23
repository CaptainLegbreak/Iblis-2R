void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0

struct Obj_1414F8020 { char pad[0x120]; const char* pName; unsigned long long nNameLength; };
struct String_1414F8020 { char aStorage[0x20]; };

// 0x00000001414F8020
String_1414F8020* sub_00000001414F8020(const Obj_1414F8020* pObj, String_1414F8020* pResult)
{
    sub_000000014005CDA0(pResult, pObj->pName, pObj->nNameLength);
    return pResult;
}
