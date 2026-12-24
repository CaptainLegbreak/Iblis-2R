// Runs the setup step, registers two tables with the store and makes sure the shared eight-slot object exists.
void sub_0000000140135760();   // 0x0000000140135760

struct Element_14006EFD0
{
    ~Element_14006EFD0();   // 0x0000000140135B60
    char pad[0x1C8];
};

struct Member_14006EFD0
{
    ~Member_14006EFD0();   // 0x0000000140077120
    __declspec(align(16)) char pad[0x10];
};

struct Object_14006EFD0
{
    Object_14006EFD0() { sub_0000000140135760(); }
    Element_14006EFD0 aElements[8];         // 0x000
    char _unk0xE40[0x10];                   // 0xE40
    Member_14006EFD0 tMember;               // 0xE50
};

extern const char g_0000000141577310[];   // 0x0000000141577310
extern char g_00000001418A2990[];   // 0x00000001418A2990

void sub_00000001405E6730();   // 0x00000001405E6730
void sub_000000014007AC20(const void* pTable, int nCount, int nFlags);   // 0x000000014007AC20

// 0x00000001405E66A0
void sub_00000001405E66A0()
{
    sub_00000001405E6730();
    sub_000000014007AC20(g_0000000141577310, 0x16, 1);
    static Object_14006EFD0 s_tObject;
    sub_000000014007AC20(g_00000001418A2990, 9, 1);
}
