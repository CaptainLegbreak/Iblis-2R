// True when 0x14015F100 finds nothing.

void* sub_000000014015F100(void* pObject);   // 0x000000014015F100

// 0x00000001402AB010
bool sub_00000001402AB010(void* pObject)
{
    return sub_000000014015F100(pObject) == nullptr;
}
