struct Object_1407513C0;

// The unique pointer's deleter: an empty class, so the link dropped its this pointer.
struct Deleter_1407513C0
{
    void operator()(Object_1407513C0* pObject) const;   // 0x00000001407513C0
};

struct UniquePtr_14152B410
{
    Object_1407513C0* pObject;
};

// file-local: the link knew that no pointer reaches it
static UniquePtr_14152B410 g_0000000141F78890;   // 0x0000000141F78890
static const void* g_0000000141F78898;   // 0x0000000141F78898
extern const char g_000000014164FF38[];  // 0x000000014164FF38
extern char g_0000000141F786F8[];        // 0x0000000141F786F8
void sub_0000000140751300(void* pObject);   // 0x0000000140751300

// 0x000000014152B410
void sub_000000014152B410()
{
    Object_1407513C0* pObject = g_0000000141F78890.pObject;
    g_0000000141F78898 = g_000000014164FF38;
    if (pObject)
        static_cast<const Deleter_1407513C0*>(nullptr)->operator()(pObject);
    sub_0000000140751300(g_0000000141F786F8);
}
