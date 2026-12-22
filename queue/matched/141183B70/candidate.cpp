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


class Message_141190260 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_141190260>(const Message_141190260& value);   // 0x0000000141190260
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1411903C0 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_1411903C0>(const Message_1411903C0& value);   // 0x00000001411903C0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141183B70 : public ::google::protobuf::Message
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint32 field1() const { return field1_; }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const Message_141190260& field2(const Message_141183B70* default_instance) const {
      return field2_ != NULL ? *field2_ : *default_instance->field2_;
    }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline bool has_field5() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline bool has_field6() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline ::google::protobuf::uint64 field6() const { return field6_; }
    inline bool has_field7() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline const Message_1411903C0& field7(const Message_141183B70* default_instance) const {
      return field7_ != NULL ? *field7_ : *default_instance->field7_;
    }
    inline bool has_field8() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline bool has_field9() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_141183B70* default_instance_;   // 0x0000000141E0F880
    int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_141190260* field2_;   // 0x18
    ::google::protobuf::uint32 field1_;   // 0x20
    ::google::protobuf::uint64 field6_;   // 0x28
    Message_1411903C0* field7_;   // 0x30
};

// ByteSize as protoc 2.6.1 writes it: nine optional fields in two has-bits blocks; the default instance is read once.
// 0x0000000141183B70
int Message_141183B70::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint32 field1 = 1;
    if (has_field1()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field1());
    }

    const Message_141183B70* default_instance = default_instance_;
    // optional .Message_141190260 field2 = 2;
    if (has_field2()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field2(default_instance));
    }

    // optional bool field3 = 3;
    if (has_field3()) {
      total_size += 1 + 1;
    }

    // optional bool field4 = 4;
    if (has_field4()) {
      total_size += 1 + 1;
    }

    // optional bool field5 = 5;
    if (has_field5()) {
      total_size += 1 + 1;
    }

    // optional uint64 field6 = 6;
    if (has_field6()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field6());
    }

    // optional .Message_1411903C0 field7 = 7;
    if (has_field7()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field7(default_instance));
    }

    // optional fixed32 field8 = 8;
    if (has_field8()) {
      total_size += 1 + 4;
    }

  }
  if (_has_bits_[8 / 32] & (0xffu << (8 % 32))) {
    // optional bool field9 = 9;
    if (has_field9()) {
      total_size += 1 + 1;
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
