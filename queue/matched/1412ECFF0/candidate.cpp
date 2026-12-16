// Classifies the opcode at pCode (a compiled-pattern opcode stream): 1 when it can be handled, 0 otherwise.
// 0x00000001412ECFF0
int sub_00000001412ECFF0(const unsigned char* pCode)
{
    switch (pCode[0])
    {
    case 0x55: case 0x56: case 0x57: case 0x58: case 0x5E: case 0x5F:
        if (pCode[1] == 0x11 || pCode[1] == 0x16)
            return 0;
        return 1;

    case 0x21: case 0x22: case 0x23: case 0x24: case 0x2A: case 0x2B: case 0x2E: case 0x2F:
    case 0x30: case 0x31: case 0x37: case 0x38: case 0x3B: case 0x3C: case 0x3D: case 0x3E:
    case 0x44: case 0x45: case 0x48: case 0x49: case 0x4A: case 0x4B: case 0x51: case 0x52:
        return 1;

    case 0x6E: case 0x6F: case 0x70:
        pCode += (pCode[0] == 0x70) ? (((unsigned long long)pCode[1] << 8) | pCode[2]) : 0x21;
        switch (*pCode)
        {
        case 0x62: case 0x63: case 0x64: case 0x65: case 0x6A: case 0x6B:
            return 1;
        }
        return 0;
    }
    return 0;
}
