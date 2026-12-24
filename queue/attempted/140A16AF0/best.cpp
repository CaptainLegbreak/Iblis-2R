using U64 = unsigned long long;

// The growable array of 0x140A16C60 (its own spelling): data, size, then the capacity with a top bit that says the
// storage is not owned.
struct Array_A16C60
{
    U64* data;
    U64 size, capacity : 63, notOwned : 1;

    void push_back(const U64& value);
    U64* begin() { return data; }
    U64* end() { return data + size; }
};
void sub_0000000140A16C60(Array_A16C60* self, U64 required);   // 0x0000000140A16C60

inline void Array_A16C60::push_back(const U64& value)
{
    const U64 index = &value - data;
    if (size == capacity)
        sub_0000000140A16C60(this, size + 1);
    U64* end = data + size;
    if (index < size)
        *end = data[index];
    else
        *end = value;
    ++size;
}

// An 8-byte status: a failure flag first, zero for success.
struct Result_140A16AF0
{
    bool bFailed;                           // 0x00
    unsigned char nKind;                    // 0x01
    int nCode;                              // 0x04

    Result_140A16AF0() : bFailed(false), nKind(0), nCode(0) {}
};

struct Source_140A16AF0
{
    Result_140A16AF0 sub_0000000140A19910();   // 0x0000000140A19910
};

struct Object_140A16AF0
{
    char pad0[0x270];
    Array_A16C60 tValues;                   // 0x270
    char pad288[0x298 - 0x288];
    Source_140A16AF0 tSource;               // 0x298
    char pad299[0x2C0 - 0x299];
    Array_A16C60 tPending;                  // 0x2C0

    Result_140A16AF0 sub_0000000140A16AF0();
};

// Runs the source at +0x298; when it succeeds, appends every pending value to the value list.
// 0x0000000140A16AF0
Result_140A16AF0 Object_140A16AF0::sub_0000000140A16AF0()
{
    Result_140A16AF0 tResult = tSource.sub_0000000140A19910();
    if (tResult.bFailed)
        return tResult;
    sub_0000000140A16C60(&tValues, tValues.size);
    for (U64 nValue : tPending)
        tValues.push_back(nValue);
    return Result_140A16AF0();
}
