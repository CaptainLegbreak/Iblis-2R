// Maps a format index to its packed type code; unknown indices give 0.
// 0x00000001412E8220
unsigned char sub_00000001412E8220(int nFormat)
{
    switch (nFormat)
    {
    case 0:
    case 16:
        return 0x84;
    case 1:
    case 17:
        return 0x85;
    case 2:
    case 18:
        return 0x82;
    case 3:
    case 19:
        return 0x83;
    case 4:
    case 20:
        return 0x87;
    case 5:
    case 21:
        return 0x86;
    case 6:
        return 0x8c;
    case 7:
        return 0x8d;
    case 8:
        return 0x8f;
    case 9:
        return 0x8e;
    case 10:
    case 12:
        return 0x80;
    case 11:
    case 13:
        return 0x81;
    case 22:
        return 0x8a;
    case 23:
        return 0x8b;
    default:
        return 0;
    }
}
