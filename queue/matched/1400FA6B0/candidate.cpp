struct D2UnitStrc
{
    int dwUnitType;
};

#pragma pack(push, 1)
struct UnitPacket_1400FA6B0
{
    unsigned char header;
    unsigned char type;
    int id;
    unsigned char mode;
    unsigned short x;
    unsigned short y;
};
#pragma pack(pop)

extern unsigned char g_0000000141D67CD0; // 0x0000000141D67CD0
void* sub_000000014027DC70(int, int); // 0x000000014027DC70
D2UnitStrc* sub_000000014006F640(void*, int, int, int, int, int, int, bool); // 0x000000014006F640
void sub_00000001400E3CC0(D2UnitStrc*); // 0x00000001400E3CC0

// 0x00000001400FA6B0
void sub_1400FA6B0_HandleUnitPacket(const UnitPacket_1400FA6B0* packet)
{
    int type = packet->type;
    int id = packet->id;
    int x = packet->x;
    int y = packet->y;
    int mode = packet->mode;
    void* context = sub_000000014027DC70(g_0000000141D67CD0, type);
    if (context)
    {
        D2UnitStrc* unit = sub_000000014006F640(context, id, mode, x, y, type, 0, false);
        if (unit && unit->dwUnitType == 1)
            sub_00000001400E3CC0(unit);
    }
}
