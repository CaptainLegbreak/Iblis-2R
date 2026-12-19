extern "C" unsigned long long __cdecl strlen(const char* sz);
#pragma intrinsic(strlen)

// Assigns a C string to the object's string member at +0x118 (same shape as 0x1406DC490).

struct Member_1406DC4F0 { char c; };
struct Obj_1406DC4F0 { unsigned char pad0[0x118]; Member_1406DC4F0 tMember; };
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00

// 0x00000001406DC4F0
void sub_00000001406DC4F0(Obj_1406DC4F0* pObj, const char* sz)
{
    Member_1406DC4F0* pMember = &pObj->tMember;
    unsigned long long nLength = *sz ? strlen(sz) : 0;
    sub_0000000140069E00(pMember, sz, nLength);
}
