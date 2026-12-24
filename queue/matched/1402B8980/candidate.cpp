// Stores the second argument in the slot only when the slot is still empty.

// 0x00000001402B8980
void sub_00000001402B8980(void** ppSlot, void* pValue)
{
    if (*ppSlot == nullptr)
    {
        *ppSlot = pValue;
    }
}
