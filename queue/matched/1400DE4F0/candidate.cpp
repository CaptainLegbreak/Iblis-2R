struct D2UnitStrc
{
    int dwUnitType;
};

#pragma pack(push, 1)
struct UnitPacket_1400DE4F0
{
    unsigned char header;
    unsigned char type;
    int id;
    unsigned char mode;
    unsigned short x;
    unsigned short y;
};
#pragma pack(pop)

extern unsigned char g_0000000141C78ABF; // 0x0000000141C78ABF
void* sub_0000000140236D60(int, int); // 0x0000000140236D60
D2UnitStrc* sub_0000000140067E60(void*, int, int, int, int, int, int, bool); // 0x0000000140067E60
void sub_00000001400CC6B0(D2UnitStrc*); // 0x00000001400CC6B0

// 0x00000001400DE4F0
void sub_1400DE4F0_HandleUnitPacket(const UnitPacket_1400DE4F0* packet)
{
    int type = packet->type;
    int id = packet->id;
    int x = packet->x;
    int y = packet->y;
    int mode = packet->mode;
    void* context = sub_0000000140236D60(g_0000000141C78ABF, type);
    if (context)
    {
        D2UnitStrc* unit = sub_0000000140067E60(context, id, mode, x, y, type, 0, false);
        if (unit && unit->dwUnitType == 1)
            sub_00000001400CC6B0(unit);
    }
}
