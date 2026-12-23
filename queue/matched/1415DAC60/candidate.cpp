extern char g_0000000142621FD8[];   // 0x0000000142621FD8
struct Object_14131BF80;
extern Object_14131BF80 g_0000000142621FC0;   // 0x0000000142621FC0
void sub_00000001405455B0(void* pObject);   // 0x00000001405455B0
// iblis: differs this at-exit caller loads only rcx, so LTCG dropped the three trailing args the callee ignores here
struct Array_140069CC0;
void sub_0000000140069CC0(Array_140069CC0* pArray);   // 0x0000000140069CC0

// Destroys two static objects at exit.
// 0x00000001415DAC60
void sub_00000001415DAC60()
{
    sub_00000001405455B0(g_0000000142621FD8);
    sub_0000000140069CC0((Array_140069CC0*)((char*)&g_0000000142621FC0));
}
