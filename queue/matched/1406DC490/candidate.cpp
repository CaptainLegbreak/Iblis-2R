
#include <cstring>

struct Member_1406DC490 { char c; };
struct Obj_1406DC490 { void* p0; Member_1406DC490 tMember; };
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

// 0x00000001406DC490
void sub_00000001406DC490(Obj_1406DC490* pObj, const char* sz)
{
    Member_1406DC490* pMember = &pObj->tMember;
    unsigned long long nLength = *sz ? strlen(sz) : 0;
    ((String_140035890*)pMember)->assign(sz, nLength);
}
