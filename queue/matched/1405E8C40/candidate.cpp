// The ChatListWidget UI type: built on first use from its name, its base type and its table of properties.
struct WidgetClass140C887D0
{
    WidgetClass140C887D0(const char* szName, long long nBase, const void* pProperties);   // 0x00000001405F5C60
    ~WidgetClass140C887D0();   // 0x00000001405F5EB0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern char g_0000000141650400[];   // 0x0000000141650400

struct ChatListWidget_00000001405E8C40 : WidgetClass140C887D0
{
    ChatListWidget_00000001405E8C40(const char* szName, long long nBase, const void* pProperties) : WidgetClass140C887D0(szName, nBase, pProperties)
    {
        pVtbl = g_0000000141650400;
    }
    ~ChatListWidget_00000001405E8C40()
    {
        pVtbl = g_0000000141650400;
    }
};

// A property a layout file can set: where it is in the object and its type.
struct PropertySize_1401AE120
{
    int nSize;                              // 0x00
    int nCountSize;                         // 0x04
    long long nCountOffset;                 // 0x08
};
struct Property_1401AE120
{
    const char* szName;                     // 0x00
    int nKind;                              // 0x08
    unsigned long long nOffset;             // 0x10
    const void* pType;                      // 0x18
    PropertySize_1401AE120 tSize;           // 0x20
};

// The first property's name (and what is 0 before its type) is on a zero-filled page of the image, so it isn't known.
// 0x00000001405E8C40
WidgetClass140C887D0* sub_00000001405E8C40()
{
    static Property_1401AE120 s_aProperties[] = {
        { nullptr, 0, 0, (const void*)((long long)sub_00000001405F6130((const char*)("ChatDataSource"))), { 4, -1, -1 } },
        { "textWidthPadding", 0, 0x204, nullptr, { 4, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static ChatListWidget_00000001405E8C40 s_tType("ChatListWidget", ((long long)sub_00000001405F6130((const char*)("RecyclingListWidget"))), s_aProperties);
    return &s_tType;
}
