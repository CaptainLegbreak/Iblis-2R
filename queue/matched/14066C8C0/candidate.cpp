
// Assigns a C string to the object's string member at +0x118 (same shape as 0x14066C860).

#include <cstring>

struct Member_14066C8C0 { char c; };
struct Obj_14066C8C0 { unsigned char pad0[0x118]; Member_14066C8C0 tMember; };
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

// 0x000000014066C8C0
void sub_000000014066C8C0(Obj_14066C8C0* pObj, const char* sz)
{
    Member_14066C8C0* pMember = &pObj->tMember;
    unsigned long long nLength = *sz ? strlen(sz) : 0;
    ((String_1400357E0*)pMember)->assign(sz, nLength);
}
