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

// WireFormatLite::MessageSizeNoVirtual<Message_14118F2C0>, out of line in the image (verified body).
// 0x000000014118F2C0
__declspec(noinline) int MessageSize_14118F2C0(const Message_14118F2C0& value)
{
  return ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(value.Message_14118F2C0::ByteSize());
}

}  // namespace

namespace google {
namespace protobuf {
namespace internal {

template <>
inline int WireFormatLite::MessageSizeNoVirtual<Message_14118F2C0>(const Message_14118F2C0& value)
{
  return MessageSize_14118F2C0(value);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141196C00 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_141196C00>(const Message_141196C00& value);   // 0x0000000141196C00
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141195D00 : public ::google::protobuf::Message
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_14118F2C0& field1() const {
      return field1_ != NULL ? *field1_ : *default_instance_->field1_;
    }
    inline int field2_size() const { return field2_.size(); }
    inline const Message_141196C00& field2(int index) const { return field2_.Get(index); }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    int ByteSize() const;
    static Message_141195D00* default_instance_;   // 0x0000000141E0F970
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_14118F2C0* field1_;   // 0x18
    ::google::protobuf::RepeatedPtrField< Message_141196C00 > field2_;   // 0x20
    bool field3_;   // 0x38
};

// 0x0000000141195D00
int Message_141195D00::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .Message_14118F2C0 field1 = 1;
    if (has_field1()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field1());
    }

    // optional bool field3 = 3;
    if (has_field3()) {
      total_size += 1 + 1;
    }

  }
  // repeated .Message_141196C00 field2 = 2;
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
