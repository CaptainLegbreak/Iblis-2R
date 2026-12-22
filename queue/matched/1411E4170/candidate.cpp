// A protobuf 2.6 generated message's ByteSize as protoc 2.6.1 writes it: one optional message field sized by the
// out-of-line MessageSizeNoVirtual 0x14118F2C0 (its verified body copied here with internal linkage so the compiler
// knows the registers it keeps, as LTCG did), then the unknown fields.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"


class Message_1411F77C0 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_1411F77C0>(const Message_1411F77C0& value);   // 0x00000001411F77C0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1411E4170 : public ::google::protobuf::Message
{
public:
    inline int field1_size() const { return field1_.size(); }
    inline const Message_1411F77C0& field1(int index) const { return field1_.Get(index); }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint64 field2() const { return field2_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::RepeatedPtrField< Message_1411F77C0 > field1_;   // 0x18
    ::google::protobuf::uint64 field2_;   // 0x30
};

// ByteSize of the message with a repeated sub-message field 1 and an optional uint64 field 2, as protoc 2.6.1 writes
// it (the has-bits block starts at field 2's bit, hence the 0x1fe mask).
// 0x00000001411E4170
int Message_1411E4170::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[1 / 32] & (0xffu << (1 % 32))) {
    // optional uint64 field2 = 2;
    if (has_field2()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field2());
    }

  }
  // repeated .Message_1411F77C0 field1 = 1;
  total_size += 1 * this->field1_size();
  for (int i = 0; i < this->field1_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
        this->field1(i));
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
