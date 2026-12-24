// A protobuf 2.6 generated message's ByteSize as protoc 2.6.1 writes it: one optional message field sized by the
// out-of-line MessageSizeNoVirtual 0x14110AD10 (its verified body copied here with internal linkage so the compiler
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


class Message_1411A3AB0 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_1411A3AB0>(const Message_1411A3AB0& value);   // 0x00000001411A3AB0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1411A0600 : public ::google::protobuf::Message
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint32 field1() const { return field1_; }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const Message_1411A3AB0& field2(const Message_1411A0600* default_instance) const {
      return field2_ != NULL ? *field2_ : *default_instance->field2_;
    }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize(const Message_1411A0600* default_instance) const;
    static Message_1411A0600* default_instance_;   // 0x0000000141D20D88
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_1411A3AB0* field2_;   // 0x18
    ::google::protobuf::uint32 field1_;   // 0x20
};

__forceinline int Message_1411A0600::ByteSize(const Message_1411A0600* default_instance) const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint32 field1 = 1;
    if (has_field1()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field1());
    }

    // optional .Message_1411A3AB0 field2 = 2;
    if (has_field2()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field2(default_instance));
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

class Message_1411A08F0 : public ::google::protobuf::Message
{
public:
    inline int field1_size() const { return field1_.size(); }
    inline const Message_1411A0600& field1(int index) const { return field1_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::RepeatedPtrField< Message_1411A0600 > field1_;   // 0x18
};

// ByteSize of the message with one repeated sub-message field, as protoc 2.6.1 writes it; LTCG inlined the element's
// ByteSize into the loop.
// 0x00000001411A08F0
int Message_1411A08F0::ByteSize() const {
  int total_size = 0;

  // repeated .Message_1411A0600 field1 = 1;
  total_size += 1 * this->field1_size();
  int i = 0;
  if (this->field1_size() > 0) {
    // LTCG read the elements' default instance once for the whole loop.
    const Message_1411A0600* default_instance = Message_1411A0600::default_instance_;
    for (; i < this->field1_size(); i++) {
      total_size +=
        ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(
          this->field1(i).ByteSize(default_instance));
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
