// Grows the table when the load factor passes the limit.
extern unsigned long long g_0000000141D27500;   // 0x0000000141D27500
extern unsigned long long g_0000000141D274F0;   // 0x0000000141D274F0
extern const float g_0000000141D27508;
void sub_00000001413ADCC0(unsigned long long nBuckets);   // 0x00000001413ADCC0

// 0x00000001413ADC40
bool sub_00000001413ADC40()
{
    if ((float)g_0000000141D27500 / (float)g_0000000141D274F0 > g_0000000141D27508)
    {
        sub_00000001413ADCC0(g_0000000141D274F0 * 2);
        return true;
    }
    return false;
}
