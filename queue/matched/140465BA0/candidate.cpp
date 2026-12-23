struct Unit_140465BA0
{
    char pad0[0xE8];
    int nX;                    // 0xE8
    int nY;                    // 0xEC
    char padF0[0x128 - 0xF0];
    unsigned int dwFlagsEx;    // 0x128
};

void* sub_00000001403772D0(void* pGame, int nX, int nY);         // 0x00000001403772D0
// iblis: differs the room found is returned in rax and tested here
struct Unit;
void sub_000000014028DB20(Unit* unit,Unit* other);   // 0x000000014028DB20

// 0x0000000140465BA0
int sub_0000000140465BA0(void* pGame, Unit_140465BA0* pUnit)
{
    if (pUnit && (pUnit->dwFlagsEx & 0x400))
    {
        void* pRoom = sub_00000001403772D0(pGame, pUnit->nX, pUnit->nY);
        if (pRoom)
            sub_000000014028DB20((Unit*)pUnit, (Unit*)pRoom);
    }
    return 1;
}
