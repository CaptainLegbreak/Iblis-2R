typedef unsigned long long size_t;

struct Vector_1408285F0;
struct Owner_14058F320;
struct Object_1408285F0
{
    Vector_1408285F0* pEntries;             // 0x00, the same list the slot counter reads
};
size_t sub_00000001408285F0(Object_1408285F0* pObject);   // 0x00000001408285F0
size_t sub_000000014058F320(Owner_14058F320* pOwner);   // 0x000000014058F320
extern size_t g_0000000141F6FEC0;   // 0x0000000141F6FEC0

// Counts consecutive calls with at most 0x20 pending: true while the run stays under 60. Nothing pending at all
// resets the run and answers false.
// 0x0000000140828580
bool sub_0000000140828580(Object_1408285F0* pOwner)
{
    if (sub_00000001408285F0(pOwner) == 0 && sub_000000014058F320((Owner_14058F320*)pOwner->pEntries) == 0)
    {
        g_0000000141F6FEC0 = 0;
        return false;
    }
    bool bResult = true;
    size_t nCount;
    if (sub_00000001408285F0(pOwner) <= 0x20)
    {
        nCount = g_0000000141F6FEC0 + 1;
        bResult = nCount < 60;
    }
    else
    {
        nCount = 0;
    }
    g_0000000141F6FEC0 = nCount;
    return bResult;
}
