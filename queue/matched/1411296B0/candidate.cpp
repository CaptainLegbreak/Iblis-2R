// WireFormatLite::MessageSizeNoVirtual for a protobuf 2.6 generated message, out of line, with its ByteSize inlined
// as protoc 2.6.1 writes it. The repeated field 4's elements are sized by the out-of-line 0x1406A88E0, whose verified
// body is copied here with internal linkage so the compiler knows the registers it keeps, as LTCG did.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"

class Message_1406A88E0 : public ::google::protobuf::Message
{
public:
    inline bool has_bit0() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
};

__forceinline int Message_1406A88E0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional fixed32
    if (has_bit0()) {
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

// WireFormatLite::MessageSizeNoVirtual<Message_1406A88E0>, out of line in the image (verified body).
// 0x00000001406A88E0
__declspec(noinline) int MessageSize_1406A88E0(const Message_1406A88E0& value)
{
  return ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(value.Message_1406A88E0::ByteSize());
}

}  // namespace

class Message_141128600 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {

template <>
inline int WireFormatLite::MessageSizeNoVirtual<Message_1406A88E0>(const Message_1406A88E0& value)
{
  return MessageSize_1406A88E0(value);
}

template <>
int WireFormatLite::MessageSizeNoVirtual<Message_141128600>(const Message_141128600& value);   // 0x0000000141128600

}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1411296B0 : public ::google::protobuf::Message
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field1() const { return *field1_; }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline int field3_size() const { return field3_.size(); }
    inline const Message_141128600& field3(int index) const { return field3_.Get(index); }
    inline int field4_size() const { return field4_.size(); }
    inline const Message_1406A88E0& field4(int index) const { return field4_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field1_;   // 0x18
    ::google::protobuf::RepeatedPtrField< Message_141128600 > field3_;   // 0x20
    ::google::protobuf::RepeatedPtrField< Message_1406A88E0 > field4_;   // 0x38
    ::google::protobuf::uint32 field2_;   // 0x50
};

__forceinline int Message_1411296B0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional bytes field1 = 1;
    if (has_field1()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::BytesSize(
          this->field1());
    }

    // optional fixed32 field2 = 2;
    if (has_field2()) {
      total_size += 1 + 4;
    }

  }
  // repeated .Message_141128600 field3 = 3;
  total_size += 1 * this->field3_size();
  for (int i = 0; i < this->field3_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
        this->field3(i));
  }

  // repeated .Message_1406A88E0 field4 = 4;
  total_size += 1 * this->field4_size();
  for (int i = 0; i < this->field4_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
        this->field4(i));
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
// 0x00000001411296B0
int WireFormatLite::MessageSizeNoVirtual<Message_1411296B0>(const Message_1411296B0& value)
{
  return LengthDelimitedSize(value.Message_1411296B0::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
