
#include <cstring>

struct Member_14066C860 { char c; };
struct Obj_14066C860 { void* p0; Member_14066C860 tMember; };
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

// 0x000000014066C860
void sub_000000014066C860(Obj_14066C860* pObj, const char* sz)
{
    Member_14066C860* pMember = &pObj->tMember;
    unsigned long long nLength = *sz ? strlen(sz) : 0;
    ((String_1400357E0*)pMember)->assign(sz, nLength);
}
