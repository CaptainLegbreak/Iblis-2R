struct Data_14092AAA0
{
    volatile double d[9];
};

// 0x000000014092AAA0
void sub_000000014092AAA0(void* pThis, const Data_14092AAA0* pData)
{
    Data_14092AAA0 tCopy;
    for (int i = 0; i < 9; ++i) tCopy.d[i] = pData->d[i];
    (void)pThis;
}
