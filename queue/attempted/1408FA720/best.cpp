struct sub_00000001408FA720_Object
{
    unsigned char pad0[0x138];
    void* pSlots[9];
};

void sub_0000000140886FB0(sub_00000001408FA720_Object* pThis);

// 0x00000001408FA720
sub_00000001408FA720_Object* sub_00000001408FA720(sub_00000001408FA720_Object* pThis)
{
    sub_0000000140886FB0(pThis);
    for (int i = 0; i < 9; ++i)
        pThis->pSlots[i] = nullptr;
    return pThis;
}
