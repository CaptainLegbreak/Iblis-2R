struct Game {
    unsigned char reserved[12];
    int mode;
};
struct Quest {
    void* callbacks;
    Game* game;
};
struct ObjectOperation;
void OBJECTS_VisitRoomTiles(ObjectOperation* operation);   // 0x0000000140411E50

// 0x140439E50
int sub_0000000140439E50(Quest* quest)
{
    if (quest->game && quest->game->mode == 2) {
        OBJECTS_VisitRoomTiles((ObjectOperation*)quest);
        return 1;
    }
    return 0;
}
