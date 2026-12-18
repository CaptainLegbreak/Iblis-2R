// The pointer the slot 0x14110C6B0 finds holds, null when there is none.

void** sub_000000014110C6B0(void* pObject);   // 0x000000014110C6B0

// 0x000000014110C690
void* sub_000000014110C690(void* pObject)
{
    if (void** ppSlot = sub_000000014110C6B0(pObject))
    {
        return *ppSlot;
    }
    return nullptr;
}
