typedef unsigned long long size_t;

struct Vector_1407B74F0;
struct Owner_140520950;
struct Object_1407B74F0
{
    Vector_1407B74F0* pEntries;             // 0x00, the same list the slot counter reads
};
size_t sub_00000001407B74F0(Object_1407B74F0* pObject);   // 0x00000001407B74F0
size_t sub_0000000140520950(Owner_140520950* pOwner);   // 0x0000000140520950
extern size_t g_0000000141E80C18;   // 0x0000000141E80C18

// Counts consecutive calls with at most 0x20 pending: true while the run stays under 60. Nothing pending at all
// resets the run and answers false.
// 0x00000001407B7480
bool sub_00000001407B7480(Object_1407B74F0* pOwner)
{
    if (sub_00000001407B74F0(pOwner) == 0 && sub_0000000140520950((Owner_140520950*)pOwner->pEntries) == 0)
    {
        g_0000000141E80C18 = 0;
        return false;
    }
    bool bResult = true;
    size_t nCount;
    if (sub_00000001407B74F0(pOwner) <= 0x20)
    {
        nCount = g_0000000141E80C18 + 1;
        bResult = nCount < 60;
    }
    else
    {
        nCount = 0;
    }
    g_0000000141E80C18 = nCount;
    return bResult;
}
