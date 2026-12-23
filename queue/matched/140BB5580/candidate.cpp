// The mouse button a window message is about, as a flag: 1 left, 2 right, 4 middle, 8 and 16 the two extra buttons (told
// apart by the high word of the message's first parameter). Returns 0 and stores 0, for any other message.
// 0x0000000140BB5580
int sub_0000000140BB5580(unsigned int nMessage, unsigned long long wParam, int* pButton)
{
    switch (nMessage)
    {
    case 0x00A1:    // WM_NCLBUTTONDOWN
    case 0x00A2:    // WM_NCLBUTTONUP
    case 0x00A3:    // WM_NCLBUTTONDBLCLK
    case 0x0201:    // WM_LBUTTONDOWN
    case 0x0202:    // WM_LBUTTONUP
        *pButton = 1;
        return 1;
    case 0x00A7:    // WM_NCMBUTTONDOWN
    case 0x00A8:    // WM_NCMBUTTONUP
    case 0x0207:    // WM_MBUTTONDOWN
    case 0x0208:    // WM_MBUTTONUP
        *pButton = 2;
        return 1;
    case 0x00A4:    // WM_NCRBUTTONDOWN
    case 0x00A5:    // WM_NCRBUTTONUP
    case 0x0204:    // WM_RBUTTONDOWN
    case 0x0205:    // WM_RBUTTONUP
        *pButton = 4;
        return 1;
    case 0x00AB:    // WM_NCXBUTTONDOWN
    case 0x00AC:    // WM_NCXBUTTONUP
    case 0x020B:    // WM_XBUTTONDOWN
    case 0x020C:    // WM_XBUTTONUP
        switch ((unsigned short)(wParam >> 16))
        {
        case 1:
            *pButton = 8;
            return 1;
        case 2:
            *pButton = 16;
            return 1;
        }
        break;
    }
    *pButton = 0;
    return 0;
}
