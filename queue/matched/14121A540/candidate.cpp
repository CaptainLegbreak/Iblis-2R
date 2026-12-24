// WireFormatLite::MessageSizeNoVirtual for a protobuf 2.6 generated message with two sub-messages, out of line,
// with its ByteSize inlined as protoc 2.6.1 writes it.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format_ltcg.h"

class Message_14110AD10 : public ::google::protobuf::Message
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

__forceinline int Message_14110AD10::ByteSize() const {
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

// WireFormatLite::MessageSizeNoVirtual<Message_14110AD10>, out of line in the image; LTCG knew it leaves r10 and
// r11 alone, which the compiler sees only for a function with internal linkage.
// 0x000000014110AD10
__declspec(noinline) int MessageSize_14110AD10(const Message_14110AD10& value)
{
  return ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(value.Message_14110AD10::ByteSize());
}

}  // namespace

class Message_14121A540 : public ::google::protobuf::Message
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_14110AD10& field1() const {
      return field1_ != NULL ? *field1_ : *default_instance_->field1_;
    }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const Message_14110AD10& field2() const {
      return field2_ != NULL ? *field2_ : *default_instance_->field2_;
    }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_14121A540* default_instance_;   // 0x0000000141D20950
    __forceinline int ByteSize() const;

private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_14110AD10* field1_;
    Message_14110AD10* field2_;
};

__forceinline int Message_14121A540::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    const Message_14121A540* pDefault = default_instance_;
    // optional message field1 = 1;
    if (has_field1()) {
      total_size += 1 + MessageSize_14110AD10(field1_ != NULL ? *field1_ : *pDefault->field1_);
    }

    // optional message field2 = 2;
    if (has_field2()) {
      total_size += 1 + MessageSize_14110AD10(field2_ != NULL ? *field2_ : *pDefault->field2_);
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

namespace google {
namespace protobuf {
namespace internal {

template <>
// 0x000000014121A540
int WireFormatLite::MessageSizeNoVirtual<Message_14121A540>(const Message_14121A540& value)
{
  return LengthDelimitedSize(value.Message_14121A540::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
