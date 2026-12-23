extern bool g_0000000141D4ADF2;   // 0x0000000141D4ADF2
long sub_0000000141545AA0(); // 0x0000000141545AA0
void sub_0000000141545AD0(); // 0x0000000141545AD0
long sub_000000014153EDF0(int nId); // 0x000000014153EDF0
long sub_14153E250_SetValues(int nId, unsigned char second, unsigned char first); // 0x000000014153E250

// 0x000000014153E190
long sub_14153E190_SetValues(int nId, const unsigned char* values)
{
    if (!(*(char*)&g_0000000141D4ADF2))
        return 0x80920005;
    if (!values)
        return 0x80920001;
    if (sub_0000000141545AA0())
        return 0x809200FF;
    if (sub_000000014153EDF0(nId) < 0)
    {
        sub_0000000141545AD0();
        return 0x80920003;
    }
    long result = sub_14153E250_SetValues(nId, values[1], values[0]);
    sub_0000000141545AD0();
    if (result < 0)
        return 0x809200FF;
    return result;
}
