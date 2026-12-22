struct D2GameStrc
{
    unsigned char reserved[368];
    int frame;                              // 0x170
};
struct D2UnitStrc
{
    int type, classId, id, mode;
};
struct ModeChange
{
    void* reserved0;
    void* reserved1;
    D2UnitStrc* unit;
    int x, y;
    void* extra1;
    void* extra2;
};

void sub_00000001403E5120(D2UnitStrc*, int, ModeChange*); // 0x1403E5120
void sub_00000001403E4A40(D2GameStrc*, ModeChange*, int); // 0x1403E4A40
void sub_0000000140336780(D2GameStrc*, D2UnitStrc*, int, unsigned int, int, int, int); // 0x140336780
// iblis: differs its definition names the same structs Game and Unit; the other callees here use D2GameStrc and D2UnitStrc

// Queues event 7 for the unit four frames ahead; a unit in mode 3 is first returned to mode 0.
// 0x00000001403DB0C0
void sub_00000001403DB0C0(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char bFlag)
{
    if (pUnit && pUnit->mode == 3)
    {
        ModeChange change;
        sub_00000001403E5120(pUnit, 0, &change);
        sub_00000001403E4A40(pGame, &change, 1);
        sub_0000000140336780(pGame, pUnit, 7, pGame->frame + 4, bFlag, 0, 0);
    }
    else if (!pUnit || pUnit->mode == 0 || pUnit->mode == 12)
    {
        sub_0000000140336780(pGame, pUnit, 7, pGame->frame + 4, bFlag, 0, 0);
    }
}
