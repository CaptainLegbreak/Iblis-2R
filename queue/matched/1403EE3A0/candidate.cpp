struct Game {
    unsigned char reserved[12];
    int mode;
};
struct Quest {
    void* callbacks;
    Game* game;
};
struct ObjectOperation;
void OBJECTS_VisitRoomTiles(ObjectOperation* operation);   // 0x00000001403B9A70

// 0x1403EE3A0
int sub_00000001403EE3A0(Quest* quest)
{
    if (quest->game && quest->game->mode == 2) {
        OBJECTS_VisitRoomTiles((ObjectOperation*)quest);
        return 1;
    }
    return 0;
}
