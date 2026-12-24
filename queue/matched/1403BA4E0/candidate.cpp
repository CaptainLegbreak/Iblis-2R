struct Unit {
    int type;
    int classId;
};
struct Event {
    void* reserved[2];
    Unit* target;
};
struct Quest {
    unsigned char data[32];
    unsigned char pending;
    unsigned char padding[607];
    void* handler;
};

// 0x1403BA4E0
void sub_00000001403BA4E0(Quest* quest, Event* event)
{
    int classId = !event->target ? -1 : event->target->classId;
    if (static_cast<unsigned short>(classId) == 377 && quest->pending == 1) {
        quest->pending = 0;
        quest->handler = nullptr;
    }
}
