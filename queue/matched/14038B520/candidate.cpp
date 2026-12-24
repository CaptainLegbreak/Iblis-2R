struct Game;
struct Unit;
int sub_000000014032D160(Game*, Unit*); // 0x14032D160
void sub_0000000140389540(Game*, Unit*); // 0x140389540

// 0x14038B520
int sub_000000014038B520(Game* game, Unit* unit)
{
    if (sub_000000014032D160(game, unit) == 2) {
        sub_0000000140389540(game, unit);
        return 2;
    }
    return 1;
}
