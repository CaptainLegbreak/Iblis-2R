// Message destructor: frees the owned sub-messages unless this is the default instance, then tears down the metadata
// and falls back to the base message vtable.
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern const char g_00000001417EBA98[];   // 0x00000001417EBA98
void sub_0000000140A7CCF0(void* pMetadata);   // 0x0000000140A7CCF0

struct SubMessage_141274090
{
    virtual ~SubMessage_141274090();
};

struct MessageBase_141274090
{
    const void* pVtbl;

    ~MessageBase_141274090() { pVtbl = g_000000014176C5F0; }
};

struct Metadata_141274090
{
    void* pData;

    ~Metadata_141274090() { sub_0000000140A7CCF0(this); }
};

struct Message_141274090 : MessageBase_141274090
{
    Metadata_141274090 tMetadata;          // 0x08
    char pad10[0x8];                // 0x10
    SubMessage_141274090* p18;   // 0x18
    SubMessage_141274090* p20;   // 0x20
    char pad28[0x8];
    SubMessage_141274090* p30;   // 0x30
    ~Message_141274090();
};

extern Message_141274090* g_0000000141E10298;   // 0x0000000141E10298

// 0x0000000141274090
Message_141274090::~Message_141274090()
{
    Message_141274090* pDefault = g_0000000141E10298;
    pVtbl = g_00000001417EBA98;
    if (this != pDefault)
    {
        delete p18;
        delete p20;
        delete p30;
    }
}
