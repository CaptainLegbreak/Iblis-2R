struct Game;
struct Unit;
void ProcessUnit(Game*, Unit*, void*); // 0x140345870

// 0x140345970
int sub_0000000140345970(Game* game, Unit* unit, void* context)
{
    ProcessUnit(game, unit, context);
    return 0;
}
