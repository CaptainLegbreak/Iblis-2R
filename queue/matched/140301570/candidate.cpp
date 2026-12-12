// Stores the second argument in the slot only when the slot is still empty.

// 0x0000000140301570
void sub_0000000140301570(void** ppSlot, void* pValue)
{
    if (*ppSlot == nullptr)
    {
        *ppSlot = pValue;
    }
}
