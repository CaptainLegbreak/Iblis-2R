// PCRE (8.x, 8-bit, LINK_SIZE 2) find_bracket: scans compiled pattern code for capturing bracket number `number`, or
// for the first lookbehind (OP_REVERSE) when `number` is negative. Returns null at OP_END.
// g_00000001416D4F80 is PRIV(OP_lengths); g_00000001416D4F40 is PRIV(utf8_table4).
extern const unsigned char g_00000001416D4F80[];   // 0x00000001416D4F80
extern const unsigned char g_00000001416D4F40[];   // 0x00000001416D4F40

// 0x00000001412CD1D0
const unsigned char* sub_00000001412CD1D0(const unsigned char* code, int utf, int number)
{
    for (;;)
    {
        unsigned char c = *code;

        if (c == 0)                     // OP_END
            return 0;

        if (c == 112)                   // OP_XCLASS
            code += (code[1] << 8) | code[2];

        else if (c == 124)              // OP_REVERSE
        {
            if (number < 0)
                return code;
            code += 3;                  // PRIV(OP_lengths)[OP_REVERSE]; LTCG folded the constant table entry

        }

        else if (c == 133 || c == 138 || c == 134 || c == 139)  // OP_CBRA, OP_SCBRA, OP_CBRAPOS, OP_SCBRAPOS
        {
            int n = (int)((code[3] << 8) | code[4]);
            if (n == number)
                return code;
            code += g_00000001416D4F80[c];
        }

        else
        {
            switch (c)
            {
            case 85:                    // OP_TYPESTAR
            case 86:
            case 87:
            case 88:
            case 89:
            case 90:
            case 94:
            case 95:
            case 96:
                if (code[1] == 15 || code[1] == 16)     // OP_PROP, OP_NOTPROP
                    code += 2;
                break;

            case 91:                    // OP_TYPEUPTO
            case 92:
            case 93:
            case 97:
                if (code[3] == 15 || code[3] == 16)
                    code += 2;
                break;

            case 149:                   // OP_MARK
            case 151:                   // OP_PRUNE_ARG
            case 153:                   // OP_SKIP_ARG
            case 155:                   // OP_THEN_ARG
                code += code[1];
                break;
            }

            code += g_00000001416D4F80[c];

            if (utf)
                switch (c)
                {
                case 29:
                case 30:
                case 31:
                case 32:
                case 33:
                case 34:
                case 35:
                case 36:
                case 37:
                case 38:
                case 39:
                case 40:
                case 41:
                case 42:
                case 43:
                case 44:
                case 45:
                case 46:
                case 47:
                case 48:
                case 49:
                case 50:
                case 51:
                case 52:
                case 53:
                case 54:
                case 55:
                case 56:
                case 57:
                case 58:
                case 59:
                case 60:
                case 61:
                case 62:
                case 63:
                case 64:
                case 65:
                case 66:
                case 67:
                case 68:
                case 69:
                case 70:
                case 71:
                case 72:
                case 73:
                case 74:
                case 75:
                case 76:
                case 77:
                case 78:
                case 79:
                case 80:
                case 81:
                case 82:
                case 83:
                case 84:
                    if (code[-1] >= 0xC0)
                        code += g_00000001416D4F40[code[-1] & 0x3F];
                    break;
                }
        }
    }
}
