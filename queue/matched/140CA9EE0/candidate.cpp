struct String_140035890;
struct StringView_0000000140C02510
{
    const char* pData;
    unsigned long long nSize;
};
String_140035890* sub_0000000140C02510(String_140035890*, const StringView_0000000140C02510*); // 0x0000000140C02510
void sub_000000014005CEC0(String_140035890*, unsigned long long);                              // 0x000000014005CEC0
// Non-original explicit hidden-result ABI view; observed inlinecapacity49 includes50 storage bytes.
struct String_CA9EE0
{
    char* data;
    unsigned long long size, capacity;
    char storage[50];
};
struct Owner_CA9EE0
{
    char pad[0x368];
    StringView_0000000140C02510 first;
    char pad378[0x40];
    StringView_0000000140C02510 third;
    char pad3C8[0x40];
    StringView_0000000140C02510 second;
};
// Returns one of three string views as an owned result, or an empty result for other indices.
// 0x0000000140CA9EE0
String_CA9EE0* sub_0000000140CA9EE0(Owner_CA9EE0* owner, String_CA9EE0* result, int index)
{
    switch (index)
    {
    case 0:
        sub_0000000140C02510((String_140035890*)result, &owner->first);
        return result;
    case 1:
        sub_0000000140C02510((String_140035890*)result, &owner->second);
        return result;
    case 2:
        sub_0000000140C02510((String_140035890*)result, &owner->third);
        return result;
    default:
        result->size = 0;
        result->data = result->storage;
        result->data[0] = 0;
        result->capacity = 0x8000000000000031ull;
        sub_000000014005CEC0((String_140035890*)result, 0);
        result->data[0] = 0;
        result->size = 0;
        return result;
    }
}
