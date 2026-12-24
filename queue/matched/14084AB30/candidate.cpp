struct sub_00000001408BC030Args
{
    void* p0;
    void* p8;
};

struct Sink_14084AA80
{
    void Disconnect();   // 0x000000014084AA80
};

// 0x000000014084AB30
void sub_000000014084AB30(void* p)
{
    sub_00000001408BC030Args tArgs;
    tArgs.p8 = p;
    tArgs.p0 = nullptr;
    ((Sink_14084AA80*)(&tArgs))->Disconnect();
}
