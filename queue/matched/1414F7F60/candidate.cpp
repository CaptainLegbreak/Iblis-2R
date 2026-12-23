struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Obj_1414F7F60 { char pad[0x80]; const char* pName; unsigned long long nNameLength; };
struct String_1414F7F60 { char aStorage[0x20]; };

// 0x00000001414F7F60
String_1414F7F60* sub_00000001414F7F60(const Obj_1414F7F60* pObj, String_1414F7F60* pResult)
{
    sub_000000014005CDA0((String_140035890*)pResult, (const char*)pObj->pName, pObj->nNameLength);
    return pResult;
}
