struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Obj_1414699C0 { char pad[0xD0]; const char* pName; unsigned long long nNameLength; };
struct String_1414699C0 { char aStorage[0x20]; };

// 0x00000001414699C0
String_1414699C0* sub_00000001414699C0(const Obj_1414699C0* pObj, String_1414699C0* pResult)
{
    sub_000000014005CDB0((String_1400357E0*)pResult, (const char*)pObj->pName, pObj->nNameLength);
    return pResult;
}
