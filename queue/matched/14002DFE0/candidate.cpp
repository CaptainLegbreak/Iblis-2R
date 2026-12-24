// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct String_1407B2BF0;
String_1407B2BF0* sub_00000001407B2BF0();   // 0x00000001407B2BF0
struct AutoMapCentersSetting_140097F30;
AutoMapCentersSetting_140097F30* sub_0000000140097F30();   // 0x0000000140097F30
struct Element_140096DD0;
struct GrowArray_140096DD0;
Element_140096DD0* sub_0000000140096DD0(GrowArray_140096DD0* pArray, const Element_140096DD0* pValue);   // 0x0000000140096DD0

// 0x000000014002DFE0
void sub_000000014002DFE0()
{
    void* pTable = ((void*)sub_00000001407B2BF0());
    void* pKey = ((void*)sub_0000000140097F30());
    sub_0000000140096DD0((GrowArray_140096DD0*)pTable, (const Element_140096DD0*)&pKey);
}
