struct sub_00000001408BBD80Args
{
    void* p0;
    void* p8;
};

struct Sink_1408BBCD0
{
    void Disconnect();   // 0x00000001408BBCD0
};

// 0x00000001408BBD80
void sub_00000001408BBD80(void* p)
{
    sub_00000001408BBD80Args tArgs;
    tArgs.p8 = p;
    tArgs.p0 = nullptr;
    ((Sink_1408BBCD0*)(&tArgs))->Disconnect();
}
