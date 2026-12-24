struct Game;
struct Unit;
int sub_00000001402F3FD0(Game* pGame, Unit* pUnit, void* p3, void* p4, int nFlag);   // 0x00000001402F3FD0

// 0x00000001402F40C0
void sub_00000001402F40C0(void* p1, void* p2, void* p3, void* p4)
{
    sub_00000001402F3FD0((Game*)p1, (Unit*)p2, p3, p4, 1);
}
