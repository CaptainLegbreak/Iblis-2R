// Stores the first argument in the slot only when the slot is still empty.

// 0x00000001402C1B40
void sub_00000001402C1B40(void* pValue, void** ppSlot)
{
    if (*ppSlot == nullptr)
    {
        *ppSlot = pValue;
    }
}
