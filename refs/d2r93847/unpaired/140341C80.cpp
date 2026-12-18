// Path accessor shape follows D2MOO (MIT); the x64 field's meaning is not yet named.
struct D2DynamicPathStrc { char pad[0xB4]; int fieldB4; };
// 0x0000000140341C80
int sub_0000000140341C80(D2DynamicPathStrc* path)
{
    return path->fieldB4;
}
