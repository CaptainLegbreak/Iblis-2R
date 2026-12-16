struct Entry_1400EC250;
struct ValueList_1400EBDF0
{
    char pad[0xB40];
    int* values;
    unsigned __int64 count;
};

float sub_00000001400EC2C0(void*, Entry_1400EC250*, void*, int); // 0x00000001400EC2C0

// 0x00000001400EBDF0
float sub_00000001400EBDF0(void* pOwner, Entry_1400EC250* pEntry, void* pTarget)
{
    auto list = static_cast<ValueList_1400EBDF0*>(pOwner);
    float best = -1.0f;
    for (int* it = list->values; it != list->values + list->count; ++it)
    {
        float value = sub_00000001400EC2C0(pOwner, pEntry, pTarget, *it);
        best = value > best ? value : best;
    }
    return best;
}
