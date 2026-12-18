// The pointer the slot 0x141120FA0 finds holds, null when there is none.

void** sub_0000000141120FA0(void* pObject);   // 0x0000000141120FA0

// 0x0000000141120F80
void* sub_0000000141120F80(void* pObject)
{
    if (void** ppSlot = sub_0000000141120FA0(pObject))
    {
        return *ppSlot;
    }
    return nullptr;
}
