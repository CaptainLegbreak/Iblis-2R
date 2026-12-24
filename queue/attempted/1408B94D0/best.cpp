struct Data_1408B94D0
{
    volatile double d[9];
};

// 0x00000001408B94D0
void sub_00000001408B94D0(void* pThis, const Data_1408B94D0* pData)
{
    Data_1408B94D0 tCopy;
    for (int i = 0; i < 9; ++i) tCopy.d[i] = pData->d[i];
    (void)pThis;
}
