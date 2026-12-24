extern unsigned long long g_00000001419996D8;   // 0x00000001419996D8
extern unsigned long long g_00000001419996C8;   // 0x00000001419996C8
extern float g_00000001419996E0;   // 0x00000001419996E0
struct BlzIntHashTable;
void sub_000000014060B700(BlzIntHashTable* pMap, unsigned long long nBuckets);   // 0x000000014060B700


// Rehashes the global map when its load factor is above the maximum.
// 0x000000014060B460
bool sub_000000014060B460()
{
    unsigned long long nBuckets = g_00000001419996C8;
    if ((float)g_00000001419996D8 / (float)nBuckets > g_00000001419996E0)
    {
        // the map itself is an argument nothing reads: link-time code generation dropped it
        sub_000000014060B700(0, nBuckets * 2);
        return true;
    }
    return false;
}
