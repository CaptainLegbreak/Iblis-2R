// WireFormatLite::MessageSizeNoVirtual for a protobuf 2.6 generated message, out of line, with its ByteSize inlined
// as protoc 2.6.1 writes it (drafted by tools/pbdecode.py from the sizes the original gives each field).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"

class Message_1411ACCC0 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_1411ACCC0>(const Message_1411ACCC0& value);   // 0x00000001411ACCC0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1411DC280 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint64 field_18() const { return field_18_; }
    inline bool has_bit1() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint64 field_38() const { return field_38_; }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::uint64 field_40() const { return field_40_; }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline ::google::protobuf::uint64 field_48() const { return field_48_; }
    inline int field_20_size() const { return field_20_.size(); }
    inline const Message_1411ACCC0& field_20(int index) const { return field_20_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint64 field_18_;   // 0x18
    ::google::protobuf::RepeatedPtrField< Message_1411ACCC0 > field_20_;   // 0x20
    ::google::protobuf::uint64 field_38_;   // 0x38
    ::google::protobuf::uint64 field_40_;   // 0x40
    ::google::protobuf::uint64 field_48_;   // 0x48
};

__forceinline int Message_1411DC280::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint64
    if (has_field_18()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field_18());
    }

    // optional fixed32
    if (has_bit1()) {
      total_size += 1 + 4;
    }

    // optional uint64
    if (has_field_38()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field_38());
    }

    // optional uint64
    if (has_field_40()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field_40());
    }

    // optional uint64
    if (has_field_48()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field_48());
    }

  }
  // repeated .Message_1411ACCC0
  total_size += 1 * this->field_20_size();
  for (int i = 0; i < this->field_20_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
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

namespace google {
namespace protobuf {
namespace internal {

template <>
// 0x00000001411DC280
int WireFormatLite::MessageSizeNoVirtual<Message_1411DC280>(const Message_1411DC280& value)
{
  return LengthDelimitedSize(value.Message_1411DC280::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
