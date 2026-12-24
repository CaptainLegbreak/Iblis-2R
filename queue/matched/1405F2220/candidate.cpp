extern unsigned long long g_0000000141999578;   // 0x0000000141999578
extern unsigned long long g_0000000141999568;   // 0x0000000141999568
extern float g_0000000141999580;   // 0x0000000141999580
struct BlzIntHashTable;
void sub_00000001405F2310(BlzIntHashTable* pMap, unsigned long long nBuckets);   // 0x00000001405F2310


// Rehashes the global map when its load factor is above the maximum.
// 0x00000001405F2220
bool sub_00000001405F2220()
{
    unsigned long long nBuckets = g_0000000141999568;
    if ((float)g_0000000141999578 / (float)nBuckets > g_0000000141999580)
    {
        // the map itself is an argument nothing reads: link-time code generation dropped it
        sub_00000001405F2310(0, nBuckets * 2);
        return true;
    }
    return false;
}
