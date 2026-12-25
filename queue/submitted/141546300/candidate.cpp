// Runs a function on one global object.

extern char g_000000014252A8C8[];   // 0x000000014252A8C8
struct Map_140063F50;
void sub_0000000140063F50(Map_140063F50* pObject);   // 0x0000000140063F50

// 0x0000000141546300
void sub_0000000141546300()
{
    sub_0000000140063F50(reinterpret_cast<Map_140063F50*>(g_000000014252A8C8));
}
