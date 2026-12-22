struct Object_1407C1C10;

// The unique pointer's deleter: an empty class, so the link dropped its this pointer.
struct Deleter_1407C1C10
{
    void operator()(Object_1407C1C10* pObject) const;   // 0x00000001407C1C10
};

struct UniquePtr_1415B9BB0
{
    Object_1407C1C10* pObject;
};

// file-local: the link knew that no pointer reaches it
static UniquePtr_1415B9BB0 g_0000000142067E80;   // 0x0000000142067E80
static const void* g_0000000142067E88;   // 0x0000000142067E88
extern const char g_000000014173CBA8[];  // 0x000000014173CBA8
extern char g_0000000142067CE8[];        // 0x0000000142067CE8
void sub_00000001407C1B50(void* pObject);   // 0x00000001407C1B50

// 0x00000001415B9BB0
void sub_00000001415B9BB0()
{
    Object_1407C1C10* pObject = g_0000000142067E80.pObject;
    g_0000000142067E88 = g_000000014173CBA8;
    if (pObject)
        static_cast<const Deleter_1407C1C10*>(nullptr)->operator()(pObject);
    sub_00000001407C1B50(g_0000000142067CE8);
}
