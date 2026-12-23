struct Game;
struct Quest {
    unsigned char reserved[20];
    unsigned char state;
    unsigned char padding[7];
    unsigned char flags;
    unsigned char data[287];
    bool timerActive;
};
void VisitPlayer(); // 0x140428780
void IteratePlayers(Quest*, int, int, void (*)(), bool); // 0x140367870

// 0x1404295A0
bool sub_00000001404295A0(Game*, Quest* quest)
{
    if (quest->state == 5) {
        quest->flags = 0;
        IteratePlayers(quest, 13, 0, VisitPlayer, true);
    }
    quest->timerActive = false;
    return true;
}
