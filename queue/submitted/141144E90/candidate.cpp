extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

void* sub_0000000141585E48(unsigned long long nSize);   // 0x0000000141585E48
// iblis: differs the verified declaration is a placeholder void(); this jump thunk to the allocator takes a size and returns the block

extern const char g_0000000141717B68[];   // 0x0000000141717B68

typedef unsigned int SizeType;

// rapidjson 1.1 CrtAllocator
struct CrtAllocator_141144E90
{
    static void* Malloc(unsigned long long size)
    {
        if (size)
            return sub_0000000141585E48(size);
        return 0;
    }
};

// rapidjson 1.1 GenericStringRef<char>
struct StringRef_141144E90
{
    const char* s;                          // 0x00
    SizeType length;                        // 0x08

    StringRef_141144E90(const char* str, SizeType len)
        : s(str ? str : g_0000000141717B68), length(len) {}
};

// rapidjson 1.1 GenericValue<UTF8<>, CrtAllocator> data, 48-bit pointers
struct Value_141144E90
{
    enum
    {
        kCopyStringFlag = 0x0C05,
        kShortStringFlag = 0x1C05,
        kMaxShortSize = 13,
    };

    union Data
    {
        struct
        {
            SizeType length;                // 0x00
            SizeType hashcode;              // 0x04
            unsigned long long str;         // 0x08 (low 48 bits)
        } s;
        struct
        {
            char str[kMaxShortSize + 1];    // 0x00; str[13] holds MaxSize - length
        } ss;
        struct
        {
            char payload[0x0E];
            unsigned short flags;           // 0x0E
        } f;
    } data_;

    void SetStringPointer(char* str)
    {
        data_.s.str = (data_.s.str & 0xFFFF000000000000ull) | (unsigned long long)str;
    }

    void SetStringRaw(StringRef_141144E90 s, CrtAllocator_141144E90& allocator)
    {
        char* str = 0;
        if (kMaxShortSize >= s.length)
        {
            data_.f.flags = kShortStringFlag;
            data_.ss.str[kMaxShortSize] = (char)(kMaxShortSize - s.length);
            str = data_.ss.str;
        }
        else
        {
            data_.f.flags = kCopyStringFlag;
            data_.s.length = s.length;
            str = (char*)allocator.Malloc((s.length + 1) * sizeof(char));
            SetStringPointer(str);
        }
        memcpy(str, s.s, s.length * sizeof(char));
        str[s.length] = '\0';
    }

    Value_141144E90(const char* s, SizeType length, CrtAllocator_141144E90& allocator);
};

// GenericValue(const Ch* s, SizeType length, Allocator& allocator): copy-string constructor.
// 0x0000000141144E90
Value_141144E90::Value_141144E90(const char* s, SizeType length, CrtAllocator_141144E90& allocator)
    : data_()
{
    SetStringRaw(StringRef_141144E90(s, length), allocator);
}
