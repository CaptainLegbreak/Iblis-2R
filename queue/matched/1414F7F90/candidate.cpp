void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0

struct Obj_1414F7F90 { char pad[0xA8]; const char* pName; unsigned long long nNameLength; };
struct String_1414F7F90 { char aStorage[0x20]; };

// 0x00000001414F7F90
String_1414F7F90* sub_00000001414F7F90(const Obj_1414F7F90* pObj, String_1414F7F90* pResult)
{
    sub_000000014005CDA0(pResult, pObj->pName, pObj->nNameLength);
    return pResult;
}
