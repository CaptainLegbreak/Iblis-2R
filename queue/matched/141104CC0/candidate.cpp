// A protobuf 2.6 generated message's ByteSize as protoc 2.6.1 writes it: an optional message sized by its type's
// ByteSize (0x1411043D0, called directly) and one sized by the out-of-line MessageSizeNoVirtual 0x14110AF80 (its
// verified body copied here with internal linkage so the compiler knows the registers it keeps, as LTCG did).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"


class Message_14110AF80 : public ::google::protobuf::Message
{
public:
    inline bool has_bit0() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline bool has_bit1() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool has_bit2() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool has_bit3() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
};

__forceinline int Message_14110AF80::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional fixed32
    if (has_bit0()) {
      total_size += 1 + 4;
    }

    // optional fixed32
    if (has_bit1()) {
      total_size += 1 + 4;
    }

    // optional fixed32
    if (has_bit2()) {
      total_size += 1 + 4;
    }

    // optional fixed32
    if (has_bit3()) {
      total_size += 1 + 4;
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

// WireFormatLite::MessageSizeNoVirtual<Message_14110AF80>, out of line in the image (verified body).
// 0x000000014110AF80
__declspec(noinline) int MessageSize_14110AF80(const Message_14110AF80& value)
{
  return ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(value.Message_14110AF80::ByteSize());
}

}  // namespace

namespace google {
namespace protobuf {
namespace internal {

template <>
inline int WireFormatLite::MessageSizeNoVirtual<Message_14110AF80>(const Message_14110AF80& value)
{
  return MessageSize_14110AF80(value);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1411043D0 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x00000001411043D0
};

class Message_141104CC0 : public ::google::protobuf::Message
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_1411043D0& field1() const {
      return field1_ != NULL ? *field1_ : *default_instance_->field1_;
    }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const Message_14110AF80& field2() const {
      return field2_ != NULL ? *field2_ : *default_instance_->field2_;
    }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    int ByteSize() const;
    static Message_141104CC0* default_instance_;   // 0x0000000141D205E8
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_1411043D0* field1_;   // 0x18
    Message_14110AF80* field2_;   // 0x20
};

// 0x0000000141104CC0
int Message_141104CC0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .Message_1411043D0 field1 = 1;
    if (has_field1()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(
          this->field1().Message_1411043D0::ByteSize());
    }

    // optional .Message_14110AF80 field2 = 2;
    if (has_field2()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field2());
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
