struct Entry_1400D4A90;
struct ValueList_1400D4470
{
    char pad[0xB40];
    int* values;
    unsigned __int64 count;
};

float sub_00000001400D4B00(void*, Entry_1400D4A90*, void*, int); // 0x00000001400D4B00

// 0x00000001400D4470
float sub_00000001400D4470(void* pOwner, Entry_1400D4A90* pEntry, void* pTarget)
{
    auto list = static_cast<ValueList_1400D4470*>(pOwner);
    float best = -1.0f;
    for (int* it = list->values; it != list->values + list->count; ++it)
    {
        float value = sub_00000001400D4B00(pOwner, pEntry, pTarget, *it);
        best = value > best ? value : best;
    }
    return best;
}
