// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct String_140823D10;
String_140823D10* sub_0000000140823D10();   // 0x0000000140823D10
struct DataSharingSetting_00000001400A4060;
DataSharingSetting_00000001400A4060* sub_00000001400A99B0();   // 0x00000001400A99B0
struct Element_1400A77F0;
struct GrowArray_1400A77F0;
Element_1400A77F0* sub_00000001400A77F0(GrowArray_1400A77F0* pArray, const Element_1400A77F0* pValue);   // 0x00000001400A77F0

// 0x000000014002E400
void sub_000000014002E400()
{
    void* pTable = ((void*)sub_0000000140823D10());
    void* pKey = ((void*)sub_00000001400A99B0());
    sub_00000001400A77F0((GrowArray_1400A77F0*)pTable, (const Element_1400A77F0*)&pKey);
}
