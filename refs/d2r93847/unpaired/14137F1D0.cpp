// The settings table for the current mode: 0x1429CDAA8 when 0x140847160 holds, else 0x1429CDB08 when 0x140847180
// holds, else null.

struct sub_000000014137F1D0_Table;

bool sub_0000000140847160();   // 0x0000000140847160
bool sub_0000000140847180();   // 0x0000000140847180
extern sub_000000014137F1D0_Table g_00000001429CDAA8;   // 0x00000001429CDAA8
extern sub_000000014137F1D0_Table g_00000001429CDB08;   // 0x00000001429CDB08

// 0x000000014137F1D0
sub_000000014137F1D0_Table* sub_000000014137F1D0()
{
    if (sub_0000000140847160())
    {
        return &g_00000001429CDAA8;
    }
    if (sub_0000000140847180())
    {
        return &g_00000001429CDB08;
    }

    return nullptr;
}
