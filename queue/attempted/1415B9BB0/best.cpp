extern void* g_0000000142067E80;        // 0x0000000142067E80
extern const void* g_0000000142067E88;  // 0x0000000142067E88
extern const char g_000000014173CBA8[]; // 0x000000014173CBA8
extern char g_0000000142067CE8[];       // 0x0000000142067CE8

void sub_00000001407C1C10(void* pUnused, void* pObject);   // 0x00000001407C1C10
void sub_00000001407C1B50(void* pObject);                  // 0x00000001407C1B50

// 0x00000001415B9BB0
void sub_00000001415B9BB0()
{
    void* pObject = g_0000000142067E80;
    g_0000000142067E88 = g_000000014173CBA8;
    if (pObject)
    {
        sub_00000001407C1C10(nullptr, pObject);
    }
    sub_00000001407C1B50(g_0000000142067CE8);
}
