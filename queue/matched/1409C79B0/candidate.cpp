// 0x000000014158F410
extern const int g_000000014158F410[256];

// Maps a code to its value, with a few codes that depend on the variant; the rest come from the table.
// 0x00000001409C79B0
int sub_00000001409C79B0(unsigned char nCode, unsigned char nVariant)
{
    switch (nCode)
    {
    case 0x83:
        return 0x38;
    case 0x84:
        return 0x29;
    case 0x85:
        return 0x2E;
    case 0x86:
        if (nVariant == 0)
        {
            return 0x2E;
        }
        if (nVariant == 1)
        {
            return 0x2F;
        }
        break;
    case 0x87:
        if (nVariant == 0)
        {
            return 0x15;
        }
        if (nVariant == 1)
        {
            return 0x16;
        }
        break;
    }
    return g_000000014158F410[nCode];
}
