struct Game;
struct Unit;
int sub_000000014033ED40(Game* pGame, Unit* pUnit, void* p3, void* p4, int nFlag);   // 0x000000014033ED40

// 0x000000014033EE30
void sub_000000014033EE30(void* p1, void* p2, void* p3, void* p4)
{
    sub_000000014033ED40((Game*)p1, (Unit*)p2, p3, p4, 1);
}
