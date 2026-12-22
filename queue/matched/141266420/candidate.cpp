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


class Message_14118E1C0 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_14118E1C0>(const Message_14118E1C0& value);   // 0x000000014118E1C0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1411ADC60 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_1411ADC60>(const Message_1411ADC60& value);   // 0x00000001411ADC60
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1411F81E0 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_1411F81E0>(const Message_1411F81E0& value);   // 0x00000001411F81E0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141266420 : public ::google::protobuf::Message
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_14118E1C0& field1(const Message_141266420* default_instance) const {
      return field1_ != NULL ? *field1_ : *default_instance->field1_;
    }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const Message_1411ADC60& field2(const Message_141266420* default_instance) const {
      return field2_ != NULL ? *field2_ : *default_instance->field2_;
    }
    inline int field3_size() const { return field3_.size(); }
    inline const Message_1411F81E0& field3(int index) const { return field3_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_141266420* default_instance_;   // 0x0000000141E10200
    int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_14118E1C0* field1_;   // 0x18
    Message_1411ADC60* field2_;   // 0x20
    ::google::protobuf::RepeatedPtrField< Message_1411F81E0 > field3_;   // 0x28
};

// ByteSize of the message with two optional sub-message fields and a repeated one, as protoc 2.6.1 writes it; the
// default instance is read once.
// 0x0000000141266420
int Message_141266420::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    const Message_141266420* default_instance = default_instance_;
    // optional .Message_14118E1C0 field1 = 1;
    if (has_field1()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field1(default_instance));
    }

    // optional .Message_1411ADC60 field2 = 2;
    if (has_field2()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field2(default_instance));
    }

  }
  // repeated .Message_1411F81E0 field3 = 3;
  total_size += 1 * this->field3_size();
  for (int i = 0; i < this->field3_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
        this->field3(i));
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
