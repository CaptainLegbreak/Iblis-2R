// Turns open-mode flags (1 append, 4 binary, 8 read, 0x10 write, 0x20 truncate; 2 is ignored) into an fopen mode string.
// 0x0000000141143480
const char* sub_0000000141143480(void* pUnused, unsigned int nFlags)
{
    switch (nFlags & ~2u)
    {
    case 0x10:
    case 0x30:
        return "wt";
    case 0x01:
    case 0x11:
        return "at";
    case 0x08:
        return "rt";
    case 0x18:
        return "r+t";
    case 0x38:
        return "w+t";
    case 0x09:
    case 0x19:
        return "a+t";
    case 0x14:
    case 0x34:
        return "wb";
    case 0x05:
    case 0x15:
        return "ab";
    case 0x0C:
        return "rb";
    case 0x1C:
        return "r+b";
    case 0x3C:
        return "w+b";
    case 0x0D:
    case 0x1D:
        return "a+b";
    }
    return nullptr;
}
