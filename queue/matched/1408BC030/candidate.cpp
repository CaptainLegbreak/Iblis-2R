struct sub_00000001408BC030Args
{
    void* p0;
    void* p8;
};

struct Sink_1408BBF80
{
    void Disconnect();   // 0x00000001408BBF80
};

// 0x00000001408BC030
void sub_00000001408BC030(void* p)
{
    sub_00000001408BC030Args tArgs;
    tArgs.p8 = p;
    tArgs.p0 = nullptr;
    ((Sink_1408BBF80*)(&tArgs))->Disconnect();
}
