
#include <cstring>

struct Member_1406DC490 { char c; };
struct Obj_1406DC490 { void* p0; Member_1406DC490 tMember; };
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00

// 0x00000001406DC490
void sub_00000001406DC490(Obj_1406DC490* pObj, const char* sz)
{
    Member_1406DC490* pMember = &pObj->tMember;
    unsigned long long nLength = *sz ? strlen(sz) : 0;
    sub_0000000140069E00(pMember, sz, nLength);
}
