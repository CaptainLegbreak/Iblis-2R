// The dmCapsule type descriptor: its name, field table, byte size, field count and default-value function.
// The field table is a function-local static built on first call from each member's offset.
struct Vec3_14003E240 { float x, y, z, w; };

struct dmCapsule_14003E240
{
    Vec3_14003E240 m_p1;   // 0x00
    Vec3_14003E240 m_p2;   // 0x10
    float m_radius;        // 0x20
    char pad0x24[0x0C];
};

struct Field_14003E240
{
    const char* szName;
    unsigned long long nOffset;
    unsigned long long nType;
};

struct TypeDesc_14003E240
{
    const char* szName;
    const Field_14003E240* pFields;
    int nSize;
    int nFields;
    void* pfnDefault;
};

struct S;
void sub_0000000140786850(S* s);   // 0x0000000140786850

extern TypeDesc_14003E240 g_0000000141DE1240;   // 0x0000000141DE1240

unsigned long long FieldType_Vec3_14003E240();
unsigned long long FieldType_Float_14003E240();

// 0x000000014003E240
void sub_000000014003E240()
{
    static Field_14003E240 s_aFields[] = {
        { "m_p1", 0x00, FieldType_Vec3_14003E240() },
        { "m_p2", 0x10, FieldType_Vec3_14003E240() },
        { "m_radius", 0x20, FieldType_Float_14003E240() },
    };
    g_0000000141DE1240.nFields = 3;
    g_0000000141DE1240.pfnDefault = (void*)&sub_0000000140786850;
    g_0000000141DE1240.pFields = s_aFields;
    g_0000000141DE1240.szName = "dmCapsule";
    g_0000000141DE1240.nSize = 0x30;
}

unsigned long long FieldType_Vec3_14003E240() { return 0xA; }
unsigned long long FieldType_Float_14003E240() { return 9; }
