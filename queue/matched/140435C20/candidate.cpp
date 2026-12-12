struct Unit;
struct Event {
    void* reserved[2];
    Unit* item;
};
struct Quest {
    unsigned char reserved[48];
    int itemCount;
};
int GetItemCode(Unit*); // 0x14026E470

// 0x140435C20
void sub_0000000140435C20(Quest* quest, Event* event)
{
    if (GetItemCode(event->item) == 543712872)
        --quest->itemCount;
}
