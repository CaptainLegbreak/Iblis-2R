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
int ApplyEffect(Game*, Unit*, Unit*, int, int, int); // 0x140437B40

// 0x140437E80
void sub_0000000140437E80(EffectContext* context, Unit* target)
{
    Effect* effect = context->effect;
    if (ApplyEffect(context->game, context->source, target, effect->id, effect->level, 0))
        ++effect->applied;
}
