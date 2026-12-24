struct Owner_F7C350
{
    char pad0[0x160];
    char tPart160[1];
};

struct Owner_140EF7E50;
struct Object_140EF7E50;
void sub_0000000140EF7E50(Owner_140EF7E50* pOwner, Object_140EF7E50* pObject);   // 0x0000000140EF7E50
bool sub_0000000140EF8190(Owner_F7C350* pOwner);   // 0x0000000140EF8190
// iblis: differs the result is tested here (test al, al after the call)
void sub_000000014077B820(Owner_F7C350* pOwner);   // 0x000000014077B820
// iblis: differs the owner is passed in rcx here (mov rcx, rbx right before the call)

// 0x0000000140EF8020
bool sub_0000000140EF8020(Owner_F7C350* pOwner)
{
    sub_0000000140EF7E50((Owner_140EF7E50*)pOwner, (Object_140EF7E50*)pOwner->tPart160);
    if (!sub_0000000140EF8190(pOwner))
        return false;
    sub_000000014077B820(pOwner);
    return true;
}
