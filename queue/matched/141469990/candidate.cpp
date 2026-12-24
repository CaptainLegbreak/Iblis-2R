struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Obj_141469990 { char pad[0xA8]; const char* pName; unsigned long long nNameLength; };
struct String_141469990 { char aStorage[0x20]; };

// 0x0000000141469990
String_141469990* sub_0000000141469990(const Obj_141469990* pObj, String_141469990* pResult)
{
    sub_000000014005CDB0((String_1400357E0*)pResult, (const char*)pObj->pName, pObj->nNameLength);
    return pResult;
}
