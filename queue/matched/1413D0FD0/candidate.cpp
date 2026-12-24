struct D2UnknownResultStrc
{
    char unk0x000[0x158];
    void* pValue;                           // 0x158
};

D2UnknownResultStrc* sub_00000001413CC260(void* pOwner);   // 0x00000001413CC260

// 0x00000001413D0FD0
void* sub_00000001413D0FD0(char* pThis)
{
    return sub_00000001413CC260(pThis - 0x10)->pValue;
}
