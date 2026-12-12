// Stores the first argument in the slot only when the slot is still empty.

// 0x000000014030A710
void sub_000000014030A710(void* pValue, void** ppSlot)
{
    if (*ppSlot == nullptr)
    {
        *ppSlot = pValue;
    }
}
