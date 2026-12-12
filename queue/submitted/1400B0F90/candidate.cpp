struct sub_00000001400B0F90_Object
{
    void* aSlots[9];            // +0x00
    long long nIndex;           // +0x48
    void* pExtra;               // +0x50

    sub_00000001400B0F90_Object();
};

// 0x00000001400B0F90
sub_00000001400B0F90_Object::sub_00000001400B0F90_Object()
{
    nIndex = -1;
    for (int i = 0; i < 9; ++i)
    {
        aSlots[i] = nullptr;
    }
    pExtra = nullptr;
}
