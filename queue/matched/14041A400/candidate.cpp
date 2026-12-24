struct Unit_14041A400
{
    char pad0[0xE8];
    int nX;                    // 0xE8
    int nY;                    // 0xEC
    char padF0[0x128 - 0xF0];
    unsigned int dwFlagsEx;    // 0x128
};

void* sub_000000014032BC80(void* pGame, int nX, int nY);         // 0x000000014032BC80
// iblis: differs the room found is returned in rax and tested here
struct Unit;
void sub_0000000140246AF0(Unit* unit,Unit* other);   // 0x0000000140246AF0

// 0x000000014041A400
int sub_000000014041A400(void* pGame, Unit_14041A400* pUnit)
{
    if (pUnit && (pUnit->dwFlagsEx & 0x400))
    {
        void* pRoom = sub_000000014032BC80(pGame, pUnit->nX, pUnit->nY);
        if (pRoom)
            sub_0000000140246AF0((Unit*)pUnit, (Unit*)pRoom);
    }
    return 1;
}
