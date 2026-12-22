// protobuf 2.6 WireFormatLite::ReadPackedPrimitive<int64, TYPE_SINT64>: reads a length-prefixed run of varints into a
// RepeatedField<int64>. CodedInputStream's ReadVarint32 (with ReadVarint32Fallback and ReadVarint32Slow), ReadVarint64
// and PopLimit, and RepeatedField::Add, are inlined as LTCG left them (BSD licence).
typedef unsigned char uint8;
typedef unsigned int uint32;
typedef unsigned long long uint64;
typedef long long int64;

namespace google { namespace protobuf {

template <typename T> inline const T& min(const T& a, const T& b) { return b < a ? b : a; }

namespace io {

class ZeroCopyInputStream;

class CodedInputStream
{
public:
    typedef int Limit;
    static const int kMaxVarintBytes = 10;

    ZeroCopyInputStream* input_;            // 0x00
    const uint8* buffer_;                   // 0x08
    const uint8* buffer_end_;               // 0x10
    int total_bytes_read_;                  // 0x18
    int overflow_bytes_;                    // 0x1C
    uint32 last_tag_;                       // 0x20
    bool legitimate_message_end_;           // 0x24
    bool aliasing_enabled_;                 // 0x25
    Limit current_limit_;                   // 0x28
    int buffer_size_after_limit_;           // 0x2C
    int total_bytes_limit_;                 // 0x30

    int BufferSize() const { return (int)(buffer_end_ - buffer_); }
    void Advance(int amount) { buffer_ += amount; }

    bool ReadVarint32(uint32* value);
    bool ReadVarint32Fallback(uint32* value);
    bool ReadVarint32Slow(uint32* value);
    bool ReadVarint64(uint64* value);
    void PopLimit(Limit limit);
    void RecomputeBufferLimits();
};

}  // namespace io

template <typename Element>
class RepeatedField
{
public:
    Element* elements_;                     // 0x00
    int current_size_;                      // 0x08
    int total_size_;                        // 0x0C

    void Add(const Element& value)
    {
        if (current_size_ == total_size_)
            Reserve(total_size_ + 1);
        elements_[current_size_++] = value;
    }
    void Reserve(int new_size);
};

}}  // namespace google::protobuf

using google::protobuf::io::CodedInputStream;
using google::protobuf::RepeatedField;

const uint8* ReadVarint32FromArray(const uint8* buffer, unsigned long long* value);   // 0x0000000140A6AFF0
bool sub_0000000140A6B230(void* input, uint64* value);   // 0x0000000140A6B230
int sub_0000000140A6AE90(CodedInputStream* input, int byte_limit);   // 0x0000000140A6AE90
void sub_0000000140A7B6B0(RepeatedField<uint64>* field, int new_size);   // 0x0000000140A7B6B0

struct sub_0000000140A6AF40_Object;
int sub_0000000140A6AF40(sub_0000000140A6AF40_Object* pObject);   // 0x0000000140A6AF40
// iblis: differs called as CodedInputStream::BytesUntilLimit

template <> inline void RepeatedField<int64>::Reserve(int new_size) { sub_0000000140A7B6B0(reinterpret_cast<RepeatedField<uint64>*>(this), new_size); }

namespace google { namespace protobuf { namespace io {

inline bool CodedInputStream::ReadVarint32Slow(uint32* value)
{
    uint64 result;
    if (!sub_0000000140A6B230(this, &result))
        return false;
    *value = (uint32)result;
    return true;
}

static inline bool ReadVarint32SlowInto(CodedInputStream* input, uint32* value, uint64* result)
{
    if (!sub_0000000140A6B230(input, result))
        return false;
    *value = (uint32)*result;
    return true;
}

inline bool CodedInputStream::ReadVarint32Fallback(uint32* value)
{
    uint64 temp;
    if (BufferSize() >= kMaxVarintBytes || (buffer_end_ > buffer_ && !(buffer_end_[-1] & 0x80)))
    {
        const uint8* end = ReadVarint32FromArray(buffer_, (unsigned long long*)&temp);
        if (end == nullptr)
            return false;
        *value = (uint32)temp;
        buffer_ = end;
        return true;
    }
    uint32 temp32;
    bool result = ReadVarint32SlowInto(this, &temp32, &temp);
    *value = temp32;
    return result;
}

inline bool CodedInputStream::ReadVarint32(uint32* value)
{
    if (buffer_ < buffer_end_ && *buffer_ < 0x80)
    {
        *value = *buffer_;
        Advance(1);
        return true;
    }
    return ReadVarint32Fallback(value);
}

inline bool CodedInputStream::ReadVarint64(uint64* value)
{
    if (buffer_ < buffer_end_ && *buffer_ < 0x80)
    {
        *value = *buffer_;
        Advance(1);
        return true;
    }
    return sub_0000000140A6B230(this, value);
}

inline void CodedInputStream::RecomputeBufferLimits()
{
    buffer_end_ += buffer_size_after_limit_;
    int closest_limit = min(current_limit_, total_bytes_limit_);
    if (closest_limit < total_bytes_read_)
    {
        buffer_size_after_limit_ = total_bytes_read_ - closest_limit;
        buffer_end_ -= buffer_size_after_limit_;
    }
    else
    {
        buffer_size_after_limit_ = 0;
    }
}

inline void CodedInputStream::PopLimit(Limit limit)
{
    current_limit_ = limit;
    RecomputeBufferLimits();
    legitimate_message_end_ = false;
}

}}}  // namespace google::protobuf::io

// 0x0000000141296230
bool sub_0000000141296230(CodedInputStream* input, RepeatedField<int64>* values)
{
    uint32 length;
    if (!input->ReadVarint32(&length))
        return false;
    CodedInputStream::Limit limit = sub_0000000140A6AE90(input, (int)length);
    while (sub_0000000140A6AF40(reinterpret_cast<sub_0000000140A6AF40_Object*>(input)) > 0)
    {
        uint64 value;
        if (!input->ReadVarint64(&value))
            return false;
        const int64 nValue = (int64)(value >> 1) ^ -(int64)(value & 1);   // zigzag
        values->Add(nValue);
    }
    input->PopLimit(limit);
    return true;
}
