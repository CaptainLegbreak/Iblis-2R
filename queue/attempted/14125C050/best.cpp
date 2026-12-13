// Message destructor: frees the owned sub-messages unless this is the default instance, then tears down the metadata
// and falls back to the base message vtable.
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern const char g_00000001417E7D50[];   // 0x00000001417E7D50
void sub_0000000140A7CCF0(void* pMetadata);   // 0x0000000140A7CCF0

struct SubMessage_14125C050
{
    virtual ~SubMessage_14125C050();
};

struct MessageBase_14125C050
{
    const void* pVtbl;

    ~MessageBase_14125C050() { pVtbl = g_000000014176C5F0; }
};

struct Metadata_14125C050
{
    void* pData;

    ~Metadata_14125C050() { sub_0000000140A7CCF0(this); }
};

struct Message_14125C050 : MessageBase_14125C050
{
    Metadata_14125C050 tMetadata;          // 0x08
    char pad10[0x8];                // 0x10
    SubMessage_14125C050* p18;   // 0x18
    SubMessage_14125C050* p20;   // 0x20
    SubMessage_14125C050* p28;   // 0x28
    ~Message_14125C050();
};

extern Message_14125C050* g_0000000141E10180;   // 0x0000000141E10180

// 0x000000014125C050
Message_14125C050::~Message_14125C050()
{
    Message_14125C050* pDefault = g_0000000141E10180;
    pVtbl = g_00000001417E7D50;
    if (this != pDefault)
    {
        delete p18;
        delete p20;
        delete p28;
    }
}
