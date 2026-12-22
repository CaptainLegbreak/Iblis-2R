// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct String_140823D10;
String_140823D10* sub_0000000140823D10();   // 0x0000000140823D10
struct AutoMapCentersSetting_1400A8C30;
AutoMapCentersSetting_1400A8C30* sub_00000001400A8C30();   // 0x00000001400A8C30
struct Element_1400A77F0;
struct GrowArray_1400A77F0;
Element_1400A77F0* sub_00000001400A77F0(GrowArray_1400A77F0* pArray, const Element_1400A77F0* pValue);   // 0x00000001400A77F0

// 0x000000014002E190
void sub_000000014002E190()
{
    void* pTable = ((void*)sub_0000000140823D10());
    void* pKey = ((void*)sub_00000001400A8C30());
    sub_00000001400A77F0((GrowArray_1400A77F0*)pTable, (const Element_1400A77F0*)&pKey);
}
