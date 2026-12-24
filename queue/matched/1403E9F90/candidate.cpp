struct Unit;
struct Event {
    void* reserved[2];
    Unit* item;
};
struct Quest {
    unsigned char reserved[48];
    int itemCount;
};
int GetItemCode(Unit*); // 0x1402275A0

// 0x1403E9F90
void sub_00000001403E9F90(Quest* quest, Event* event)
{
    if (GetItemCode(event->item) == 543712872)
        --quest->itemCount;
}
