// WireFormatLite::MessageSizeNoVirtual for a protobuf 2.6 generated message, out of line, with its ByteSize inlined
// as protoc 2.6.1 writes it: an ByteSize.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"

class Message_14118F2C0 : public ::google::protobuf::Message
{
public:
    inline bool has_bit0() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline bool has_bit1() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
};

__forceinline int Message_14118F2C0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional fixed64
    if (has_bit0()) {
      total_size += 1 + 8;
    }

    // optional fixed64
    if (has_bit1()) {
      total_size += 1 + 8;
    }

  }
  if (!unknown_fields().empty()) {
    total_size +=
      ::google::protobuf::internal::WireFormat::ComputeUnknownFieldsSize(
        unknown_fields());
  }
  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}

namespace {

// WireFormatLite::MessageSizeNoVirtual<Message_14118F2C0>, out of line in the image; defined here so its registers are known, as LTCG knew them.
// 0x000000014118F2C0
__declspec(noinline) int MessageSize_14118F2C0(const Message_14118F2C0& value)
{
    return ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(value.Message_14118F2C0::ByteSize());
}

}  // namespace

class Message_141196C00 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_141196C00>(const Message_141196C00& value);   // 0x0000000141196C00
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_14121F4B0 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_14118F2C0& field_18(const Message_14121F4B0* default_instance) const {
      return field_18_ != NULL ? *field_18_ : *default_instance->field_18_;
    }
    inline int field_20_size() const { return field_20_.size(); }
    inline const Message_141196C00& field_20(int index) const { return field_20_.Get(index); }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const Message_14118F2C0& field_38(const Message_14121F4B0* default_instance) const {
      return field_38_ != NULL ? *field_38_ : *default_instance->field_38_;
    }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_14121F4B0* default_instance_;   // 0x0000000141E0FF58
    int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_14118F2C0* field_18_;   // 0x18
    ::google::protobuf::RepeatedPtrField< Message_141196C00 > field_20_;   // 0x20
    Message_14118F2C0* field_38_;   // 0x38
    bool field_40_;   // 0x40
};

// ByteSize of the message with optional sub-message field 1, repeated sub-message field 2 and optional sub-message
// field 3, as protoc 2.6.1 writes it.
// 0x000000014121F4B0
int Message_14121F4B0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    const Message_14121F4B0* default_instance = default_instance_;
    // optional .Message_14118F2C0 = 1
    if (has_field_18()) {
      total_size += 1 +
        MessageSize_14118F2C0(this->field_18(default_instance));
    }

    // optional bool = 3
    if (has_field_40()) {
      total_size += 1 + 1;
    }

    // optional .Message_14118F2C0 = 4
    if (has_field_38()) {
      total_size += 1 +
        MessageSize_14118F2C0(this->field_38(default_instance));
    }

  }
  // repeated .Message_141196C00 = 2
  total_size += 1 * this->field_20_size();
  for (int i = 0; i < this->field_20_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
        this->field_20(i));
  }

  if (!unknown_fields().empty()) {
    total_size +=
      ::google::protobuf::internal::WireFormat::ComputeUnknownFieldsSize(
        unknown_fields());
  }
  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
