// Runs the setup step, registers two tables with the store and makes sure the shared eight-slot object exists.
void sub_00000001401619A0();   // 0x00000001401619A0

struct Element_140079D20
{
    ~Element_140079D20();   // 0x0000000140161DA0
    char pad[0x1C8];
};

struct Member_140079D20
{
    ~Member_140079D20();   // 0x0000000140085E30
    __declspec(align(16)) char pad[0x10];
};

struct Object_140079D20
{
    Object_140079D20() { sub_00000001401619A0(); }
    Element_140079D20 aElements[8];         // 0x000
    char _unk0xE40[0x10];                   // 0xE40
    Member_140079D20 tMember;               // 0xE50
};

extern const char g_00000001416590B0[];   // 0x00000001416590B0
extern char g_0000000141991970[];   // 0x0000000141991970

void sub_0000000140656060();   // 0x0000000140656060
void sub_0000000140089DC0(const void* pTable, int nCount, int nFlags);   // 0x0000000140089DC0

// 0x0000000140655FD0
void sub_0000000140655FD0()
{
    sub_0000000140656060();
    sub_0000000140089DC0(g_00000001416590B0, 0x16, 1);
    static Object_140079D20 s_tObject;
    sub_0000000140089DC0(g_0000000141991970, 9, 1);
}
