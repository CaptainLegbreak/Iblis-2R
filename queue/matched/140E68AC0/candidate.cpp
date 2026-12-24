typedef union __declspec(intrin_type) __declspec(align(16)) __m128 { float a[4]; } __m128;
extern "C" __m128 _mm_loadu_ps(const float*);
extern "C" void _mm_storeu_ps(float*, __m128);
extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Field_140E68AC0
{
    unsigned int kind;                      // 0x00
    unsigned int type;                      // 0x04
    unsigned int other;                     // 0x08
};
struct Row_140E68AC0
{
    long long* offsets;                     // 0x00
    unsigned long long unused;              // 0x08
    unsigned int id;                        // 0x10
    unsigned int padding;                   // 0x14
};
struct Layout_140E68AC0
{
    char pad0[0x28];
    Field_140E68AC0* fields;                // 0x28
    char gap30[8];
    unsigned int rowCount;                  // 0x38
    unsigned int gap3c;                     // 0x3C
    Row_140E68AC0* rows;                    // 0x40
    void* gap48;                            // 0x48
    char* dense;                            // 0x50
};

inline long long* FindOffsets_140E68AC0(Layout_140E68AC0* layout, unsigned int id)
{
    auto it = layout->rows, end = it + layout->rowCount;
    while (it != end)
    {
        if (([id](const Row_140E68AC0& row) { return row.id == id; })(*it))
            return it->offsets;
        ++it;
    }
    return nullptr;
}

struct Storage_140E68AC0
{
    char pad0[0x10];
    char* bytes;                            // 0x10
};
struct Value_140E68AC0
{
    void* data;                             // 0x00
    union
    {
        struct
        {
            unsigned int count, kind;       // 0x08, 0x0C
        };
        unsigned long long metadata;
    };
    Value_140E68AC0() : data(nullptr), metadata(0) {}
    Value_140E68AC0(void* p, unsigned int c, unsigned int k) : data(p), count(c), kind(k) {}
    Value_140E68AC0& operator=(const Value_140E68AC0& other)
    {
        float* to = (float*)this;
        _mm_storeu_ps(to, _mm_loadu_ps((const float*)&other));
        return *this;
    }
};
struct View_140E68AC0
{
    Storage_140E68AC0* storage;             // 0x00
    unsigned int gap08, count, gap10, id;   // 0x08
    Layout_140E68AC0* layout;               // 0x18
    Value_140E68AC0 sub_0000000140E68AC0(unsigned int index);
};

// Resolves a typed field view from row-specific offsets or compact external storage.
// 0x0000000140E68AC0
Value_140E68AC0 View_140E68AC0::sub_0000000140E68AC0(unsigned int index)
{
    Value_140E68AC0 result = {};
    if (index != (unsigned int)g_0000000141C48F60)
    {
        auto offsetAt = [index](long long* offsets) { return offsets[index]; };
        auto field = layout->fields + index;
        if (field->type == 0x1A)
        {
            long long offset = offsetAt(FindOffsets_140E68AC0(layout, id));
            void* data;
            if (offset >= 0)
                data = storage->bytes + offset;
            else
                data = layout->dense + ((unsigned int)~offset) * 64ull;
            result = Value_140E68AC0{ data, count, field->kind };
        }
        return result;
    }
    return result;
}
