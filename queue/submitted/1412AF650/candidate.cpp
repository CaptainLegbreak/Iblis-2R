// WireFormatLite::MessageSizeNoVirtual for a protobuf 2.6 generated message (a sub-message and a repeated
// sub-message), out of line, with its ByteSize inlined as protoc 2.6.1 writes it.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format_ltcg.h"

class Message_14118F2C0;
class Message_141196C00;
namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_14118F2C0>(const Message_14118F2C0& value);   // 0x000000014118F2C0
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_141196C00>(const Message_141196C00& value);   // 0x0000000141196C00
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1412AF650 : public ::google::protobuf::Message
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_14118F2C0& field1() const {
      return field1_ != NULL ? *field1_ : *default_instance_->field1_;
    }
    inline int field2_size() const { return field2_.size(); }
    inline const Message_141196C00& field2(int index) const { return field2_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_1412AF650* default_instance_;   // 0x0000000141E0F950
    __forceinline int ByteSize() const;

private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_14118F2C0* field1_;
    ::google::protobuf::RepeatedPtrField< Message_141196C00 > field2_;
};

__forceinline int Message_1412AF650::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional message field1 = 1;
    if (has_field1()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field1());
    }

  }
  // repeated message field2 = 2;
  total_size += 1 * this->field2_size();
  for (int i = 0; i < this->field2_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
        this->field2(i));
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
// 0x00000001412AF650
int WireFormatLite::MessageSizeNoVirtual<Message_1412AF650>(const Message_1412AF650& value)
{
  return LengthDelimitedSize(value.Message_1412AF650::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
