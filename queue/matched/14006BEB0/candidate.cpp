extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

struct Arena_14006B3A0;
void* sub_000000014006B3A0(Arena_14006B3A0* pArena, size_t nSize);   // 0x000000014006B3A0

typedef unsigned int SizeType;

// rapidjson 1.1 GenericStringRef<char>
struct StringRef_14006BEB0
{
    const char* s;                          // 0x00
    SizeType length;                        // 0x08
};

// rapidjson 1.1 GenericValue<UTF8<>, MemoryPoolAllocator<>> data, 48-bit pointers
struct Value_14006BEB0
{
    enum
    {
        kCopyStringFlag = 0x0C05,
        kShortStringFlag = 0x1C05,
        kMaxShortSize = 13,
    };

    union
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

    void SetStringRaw(const StringRef_14006BEB0& s, void* allocator);
};

// GenericValue::SetStringRaw(StringRefType, Allocator&): copies the string inline when it fits, else into the pool.
// 0x000000014006BEB0
void Value_14006BEB0::SetStringRaw(const StringRef_14006BEB0& s, void* allocator)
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
        str = (char*)sub_000000014006B3A0((Arena_14006B3A0*)allocator, (s.length + 1) * sizeof(char));
        SetStringPointer(str);
    }
    memcpy(str, s.s, s.length * sizeof(char));
    str[s.length] = '\0';
}
