struct sub_00000001408BBD80Args
{
    void* p0;
    void* p8;
};

void sub_00000001408BBCD0(sub_00000001408BBD80Args* pArgs);   // 0x00000001408BBCD0

// 0x00000001408BBD80
void sub_00000001408BBD80(void* p)
{
    sub_00000001408BBD80Args tArgs;
    tArgs.p8 = p;
    tArgs.p0 = nullptr;
    sub_00000001408BBCD0(&tArgs);
}
