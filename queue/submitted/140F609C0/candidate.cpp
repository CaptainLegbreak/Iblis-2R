struct Vec2
{
    float x, y;
};
struct Record
{
    void* a;                    // 0x00
    void* b;                    // 0x08
    void* c;                    // 0x10
    Vec2 position;              // 0x18
};
struct Records
{
    Record* data;               // 0x00
    unsigned int count;         // 0x08

    bool Empty() const { return data == nullptr || count == 0; }
};
struct Owner
{
    char prefix[0x18];
    Records tRecords;           // 0x18
};
// Hands out the wanted ones of the three curves of an entry (the last entry for a number past the end) and the entry's range, and says
// whether there is any curve.
// 0x0000000140F609C0
bool sub_0000000140F609C0(Owner* self, unsigned index, void** a, void** b, void** c, Vec2* out, unsigned flags)
{
    const Records& tRecords = self->tRecords;
    Record* const data = tRecords.data;
    const unsigned int count = tRecords.count;
    if (!tRecords.Empty())
    {
        const bool hasA = (flags & 1) != 0;
        const bool hasB = ((flags >> 1) & 1) != 0;
        const bool hasC = ((flags >> 2) & 1) != 0;
        const unsigned int n = count - 1 < index ? count - 1 : index;
        void* const av = hasA ? data[n].a : nullptr;
        void* const bv = hasB ? data[n].b : nullptr;
        void* const cv = hasC ? data[n].c : nullptr;
        *a = av;
        *b = bv;
        *c = cv;
        *out = data[n].position;
        return av || bv || cv;
    }
    *a = nullptr;
    *b = nullptr;
    *c = nullptr;
    *out = Vec2{0, 0};
    return false;
}
