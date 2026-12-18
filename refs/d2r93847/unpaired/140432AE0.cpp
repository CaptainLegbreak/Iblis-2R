struct sub_0000000140432AE0_Args
{
    void* pFirst;                                    // +0x00
    void* pSecond;                                   // +0x08
    int nValue;                                      // +0x10
    void* pThird;                                    // +0x18
};

typedef void* (*sub_0000000140432AE0_Callback)(sub_0000000140432AE0_Args* pArgs);

// 0x0000000140432AE0
void* sub_0000000140432AE0(void* pFirst, void* pSecond, sub_0000000140432AE0_Callback pfCallback, void* pThird)
{
    sub_0000000140432AE0_Args tArgs;
    tArgs.pFirst = pFirst;
    tArgs.pSecond = pSecond;
    tArgs.pThird = pThird;
    tArgs.nValue = 0;
    return pfCallback(&tArgs);
}
