struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Obj_141469960 { char pad[0x80]; const char* pName; unsigned long long nNameLength; };
struct String_141469960 { char aStorage[0x20]; };

// 0x0000000141469960
String_141469960* sub_0000000141469960(const Obj_141469960* pObj, String_141469960* pResult)
{
    sub_000000014005CDB0((String_1400357E0*)pResult, (const char*)pObj->pName, pObj->nNameLength);
    return pResult;
}
