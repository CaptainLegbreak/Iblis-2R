
// Assigns a C string to the object's string member at +0xC0 (same shape as 0x14066C860).

#include <cstring>

struct Member_14066C890 { char c; };
struct Obj_14066C890 { unsigned char pad0[0xC0]; Member_14066C890 tMember; };
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

// 0x000000014066C890
void sub_000000014066C890(Obj_14066C890* pObj, const char* sz)
{
    Member_14066C890* pMember = &pObj->tMember;
    unsigned long long nLength = *sz ? strlen(sz) : 0;
    ((String_1400357E0*)pMember)->assign(sz, nLength);
}
