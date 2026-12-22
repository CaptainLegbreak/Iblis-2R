// A dynamic initializer: stands for the compiler's ??__E symbol of a type descriptor for bcMtx44 (name, its four
// row fields, byte size and count, and its function).
void sub_000000014005F410();   // 0x000000014005F410

// One field of a described type: its name, byte offset and type code.
struct Field_14003D1E0
{
    const char* pName;                      // 0x00
    unsigned long long nOffset;             // 0x08
    unsigned long long nType;               // 0x10

    Field_14003D1E0(const char* pName_, unsigned long long nOffset_, unsigned long long nType_)
    {
        nType = nType_;
        pName = pName_;
        nOffset = nOffset_;
    }
};

extern const char* g_0000000141DE10C0;   // 0x0000000141DE10C0
extern const Field_14003D1E0* g_0000000141DE10C8;   // 0x0000000141DE10C8
extern int g_0000000141DE10D0;   // 0x0000000141DE10D0
extern int g_0000000141DE10D4;   // 0x0000000141DE10D4
extern void (*g_0000000141DE10D8)();   // 0x0000000141DE10D8

// 0x000000014003D1E0
void sub_000000014003D1E0()
{
    static const Field_14003D1E0 s_aFields[4] = {
        Field_14003D1E0("cx", 0x00, 0xA),
        Field_14003D1E0("cy", 0x10, 0xA),
        Field_14003D1E0("cz", 0x20, 0xA),
        Field_14003D1E0("cw", 0x30, 0xA),
    };
    g_0000000141DE10D4 = 4;
    g_0000000141DE10D8 = sub_000000014005F410;
    g_0000000141DE10C8 = s_aFields;
    g_0000000141DE10C0 = "bcMtx44";
    g_0000000141DE10D0 = 0x40;
}
