extern bool g_0000000141C5BBF2;   // 0x0000000141C5BBF2
long sub_00000001414B7460(); // 0x00000001414B7460
void sub_00000001414B7490(); // 0x00000001414B7490
long sub_00000001414B07B0(int nId); // 0x00000001414B07B0
long sub_1414AFC10_SetValues(int nId, unsigned char second, unsigned char first); // 0x00000001414AFC10

// 0x00000001414AFB50
long sub_1414AFB50_SetValues(int nId, const unsigned char* values)
{
    if (!(*(char*)&g_0000000141C5BBF2))
        return 0x80920005;
    if (!values)
        return 0x80920001;
    if (sub_00000001414B7460())
        return 0x809200FF;
    if (sub_00000001414B07B0(nId) < 0)
    {
        sub_00000001414B7490();
        return 0x80920003;
    }
    long result = sub_1414AFC10_SetValues(nId, values[1], values[0]);
    sub_00000001414B7490();
    if (result < 0)
        return 0x809200FF;
    return result;
}
