struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Obj_1414F7F90 { char pad[0xA8]; const char* pName; unsigned long long nNameLength; };
struct String_1414F7F90 { char aStorage[0x20]; };

// 0x00000001414F7F90
String_1414F7F90* sub_00000001414F7F90(const Obj_1414F7F90* pObj, String_1414F7F90* pResult)
{
    sub_000000014005CDA0((String_140035890*)pResult, (const char*)pObj->pName, pObj->nNameLength);
    return pResult;
}
