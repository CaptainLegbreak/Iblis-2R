struct Unit;
struct Game;
struct Effect {
    int id;
    int level;
    int reserved;
    int applied;
};
struct EffectContext {
    Game* game;
    Unit* source;
    void* reserved;
    Effect* effect;
};
int ApplyEffect(Game*, Unit*, Unit*, int, int, int); // 0x1404831A0

// 0x1404834E0
void sub_00000001404834E0(EffectContext* context, Unit* target)
{
    Effect* effect = context->effect;
    if (ApplyEffect(context->game, context->source, target, effect->id, effect->level, 0))
        ++effect->applied;
}
