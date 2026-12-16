extern const unsigned int g_0000000141671F90[];   // 0x0000000141671F90

// Returns the flag bit for the given usage; usage 9 picks 0x10 or 4 from the kind's table flags, and unknown usages give 0.
// 0x0000000140A204E0
unsigned int sub_0000000140A204E0(unsigned char nKind, unsigned char nUsage)
{
    switch (nUsage)
    {
    case 0:
        return 0;
    case 1:
        return 0x80;
    case 2:
        return 0xA0;
    case 3:
        return 0x40;
    case 4:
        return 0x60;
    case 5:
        return 0xC0;
    case 6:
        return 0xE0;
    case 8:
        return 8;
    case 7:
        return 0x20;
    case 9:
        return (g_0000000141671F90[nKind] & 0x20) ? 0x10 : 4;
    case 11:
        return 0x400;
    case 12:
        return 0x800;
    case 13:
        return 0x1000;
    case 14:
        return 0x2000;
    }
    return 0;
}
