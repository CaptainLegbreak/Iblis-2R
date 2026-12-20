// PCRE (8.x, 8-bit, LINK_SIZE 2) adjust_recurse: after a group is moved by `adjust` bytes, fixes the offsets of
// OP_RECURSE items inside it that point after the group start, and every forward reference saved since
// save_hwm_offset in the compile workspace.
// g_00000001416D4F80 is PRIV(OP_lengths); g_00000001416D4F40 is PRIV(utf8_table4).
extern const unsigned char g_00000001416D4F80[];   // 0x00000001416D4F80
extern const unsigned char g_00000001416D4F40[];   // 0x00000001416D4F40

// The compile data fields used here.
struct CompileData_1412CF430
{
    char aPad00[0x20];
    unsigned char* start_workspace;   // 0x20
    const unsigned char* start_code;  // 0x28
    char aPad30[0x10];
    unsigned char* hwm;               // 0x40
};

#define GET(a, n) (unsigned int)(((a)[n] << 8) | (a)[(n) + 1])
#define PUT(a, n, d) ((a)[n] = (unsigned char)((d) >> 8), (a)[(n) + 1] = (unsigned char)((d) & 255))

// find_recurse: the next OP_RECURSE in the code, or null at OP_END.
static inline const unsigned char* find_recurse(const unsigned char* code, int utf)
{
    for (;;)
    {
        unsigned char c = *code;

        if (c == 0)                     // OP_END
            return 0;

        if (c == 117)                   // OP_RECURSE
            return code;

        if (c == 112)                   // OP_XCLASS
            code += GET(code, 1);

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

// 0x00000001412CF430
void sub_00000001412CF430(unsigned char* group, int adjust, int utf, CompileData_1412CF430* cd, unsigned long long save_hwm_offset)
{
    int offset;
    unsigned char* hc;
    unsigned char* ptr = group;

    while ((ptr = (unsigned char*)find_recurse(ptr, utf)) != 0)
    {
        for (hc = cd->start_workspace + save_hwm_offset; hc < cd->hwm; hc += 2)
        {
            offset = (int)GET(hc, 0);
            if (cd->start_code + offset == ptr + 1)
                break;
        }

        if (hc >= cd->hwm)
        {
            offset = (int)GET(ptr, 1);
            if (cd->start_code + offset >= group)
                PUT(ptr, 1, offset + adjust);
        }

        ptr += 3;
    }

    for (hc = cd->start_workspace + save_hwm_offset; hc < cd->hwm; hc += 2)
    {
        offset = (int)GET(hc, 0);
        PUT(hc, 0, offset + adjust);
    }
}
