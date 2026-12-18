// The pointer the slot 0x141120EE0 finds holds, null when there is none.

void** sub_0000000141120EE0(void* pObject);   // 0x0000000141120EE0

// 0x0000000141120EC0
void* sub_0000000141120EC0(void* pObject)
{
    if (void** ppSlot = sub_0000000141120EE0(pObject))
    {
        return *ppSlot;
    }
    return nullptr;
}
