struct Unit
{
    int type;                               // 0x00
    int classId;                            // 0x04
    int id;                                 // 0x08
};

struct Game
{
    unsigned char reserved[0x18F90];
    int objectIds[3];                       // 0x18F90
    unsigned char padding[0x18FA8 - 0x18F9C];
    int objectModes[3];                     // 0x18FA8
};

struct ObjectOperation
{
    Game* game;                             // 0x00
    Unit* unit;                             // 0x08
};

void sub_000000014027F320(Unit*, int); // 0x14027F320

// 0x000000014036F780
void sub_000000014036F780(ObjectOperation* event)
{
    Game* game = event->game;
    if (!event->unit)
        return;
    int* pMode;
    int* pId;
    switch (event->unit->classId) {
    case 584: pMode = &game->objectModes[0]; pId = &game->objectIds[0]; break;
    case 585: pMode = &game->objectModes[1]; pId = &game->objectIds[1]; break;
    case 586: pMode = &game->objectModes[2]; pId = &game->objectIds[2]; break;
    default: return;
    }
    *pId = event->unit->id;
    sub_000000014027F320(event->unit, *pMode);
}
