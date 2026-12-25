// Runs a function on one global object.

extern char g_0000000141DCE230[];   // 0x0000000141DCE230
struct Map_140084B00;
void sub_0000000140084B00(Map_140084B00* pObject);   // 0x0000000140084B00

// 0x000000014154C9B0
void sub_000000014154C9B0()
{
    sub_0000000140084B00(reinterpret_cast<Map_140084B00*>(g_0000000141DCE230));
}
