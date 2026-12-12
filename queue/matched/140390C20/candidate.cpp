struct Game;
struct Unit;
void ProcessUnit(Game*, Unit*, void*); // 0x140390B20

// 0x140390C20
int sub_0000000140390C20(Game* game, Unit* unit, void* context)
{
    ProcessUnit(game, unit, context);
    return 0;
}
