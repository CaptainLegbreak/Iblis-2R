struct sub_00000001408BBD80Args
{
    void* p0;
    void* p8;
};

struct Sink_14084A7D0
{
    void Disconnect();   // 0x000000014084A7D0
};

// 0x000000014084A880
void sub_000000014084A880(void* p)
{
    sub_00000001408BBD80Args tArgs;
    tArgs.p8 = p;
    tArgs.p0 = nullptr;
    ((Sink_14084A7D0*)(&tArgs))->Disconnect();
}
