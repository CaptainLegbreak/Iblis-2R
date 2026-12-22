// iblis: std:c++17
#include <optional>

struct Value_140C04090
{
    char pad00[0x10];
    unsigned int _has_bits_[1];             // 0x10
    int _cached_size_;                      // 0x14
    unsigned int value_;                    // 0x18

    bool has_value() const { return (_has_bits_[0] & 0x1u) != 0; }
    unsigned int value() const { return value_; }
};

struct Message_141E0F938
{
    char pad00[0x10];
    unsigned int _has_bits_[1];             // 0x10
    int _cached_size_;                      // 0x14
    Value_140C04090* first_;                // 0x18
    Value_140C04090* second_;               // 0x20

    static Message_141E0F938* default_instance_;   // 0x0000000141E0F938

    bool has_first() const { return (_has_bits_[0] & 0x1u) != 0; }
    const Value_140C04090& first(const Message_141E0F938* pDefault) const { return first_ != nullptr ? *first_ : *pDefault->first_; }
    bool has_second() const { return (_has_bits_[0] & 0x2u) != 0; }
    const Value_140C04090& second(const Message_141E0F938* pDefault) const { return second_ != nullptr ? *second_ : *pDefault->second_; }
};

struct Other_140C04090
{
    char pad00[0x10];
    unsigned int _has_bits_[1];             // 0x10
    char pad14[0x1C];
    void* third_;                           // 0x30
    char pad38[4];
    unsigned int fourth_;                   // 0x3C

    bool has_third() const { return (_has_bits_[0] & 0x4u) != 0; }
    bool has_fourth() const { return (_has_bits_[0] & 0x8u) != 0; }
};

struct Registry_140C062C0
{
    char pad000000[0x50B4B0];
    Message_141E0F938 tFirst;               // 0x50B4B0
    Other_140C04090 tSecond;                // 0x50B4D8
};
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
void sub_0000000140C0FE30(void* pOptional, const void* pValue);   // 0x0000000140C0FE30

struct Overrides_140C04090
{
    std::optional<int> tFirst;                  // 0x00
    std::optional<unsigned long long> tSecond;  // 0x08
    std::optional<int> tFourth;                 // 0x18
    char tThird[1];                             // 0x20
};

// Copies the settings that are present in the two messages into the optional values.
// 0x0000000140C04090
void sub_0000000140C04090(Overrides_140C04090* pOut)
{
    Registry_140C062C0* pRegistry = sub_0000000140C062C0();
    const Message_141E0F938* pDefault = Message_141E0F938::default_instance_;
    const Message_141E0F938& tFirst = pRegistry->tFirst;
    if (tFirst.has_first() && tFirst.first(pDefault).has_value())
        pOut->tFirst = tFirst.first(pDefault).value();
    if (tFirst.has_second() && tFirst.second(pDefault).has_value())
        pOut->tSecond = tFirst.second(pDefault).value();
    const Other_140C04090& tSecond = pRegistry->tSecond;
    if (tSecond.has_third())
        sub_0000000140C0FE30(pOut->tThird, tSecond.third_);
    if (tSecond.has_fourth())
        pOut->tFourth = tSecond.fourth_;
}
