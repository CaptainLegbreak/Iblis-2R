// A protobuf 2.6 generated message's ByteSize as protoc 2.6.1 writes it: one optional message field sized by the
// out-of-line MessageSizeNoVirtual 0x14118E1C0 (its verified body copied here with internal linkage so the compiler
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
public:
    inline bool has_bit0() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline bool has_bit1() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint32 field_20() const { return field_20_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    char aUnknown018[0x20 - 0x18];
    ::google::protobuf::uint32 field_20_;   // 0x20
};

__forceinline int Message_14118E1C0::ByteSize() const {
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

    // optional uint32
    if (has_field_20()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_20());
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

// WireFormatLite::MessageSizeNoVirtual<Message_14118E1C0>, out of line in the image (verified body).
// 0x000000014118E1C0
__declspec(noinline) int MessageSize_14118E1C0(const Message_14118E1C0& value)
{
  return ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(value.Message_14118E1C0::ByteSize());
}

}  // namespace

namespace google {
namespace protobuf {
namespace internal {

template <>
inline int WireFormatLite::MessageSizeNoVirtual<Message_14118E1C0>(const Message_14118E1C0& value)
{
  return MessageSize_14118E1C0(value);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1411AC8A0 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_1411AC8A0>(const Message_1411AC8A0& value);   // 0x00000001411AC8A0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1411ADC60 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_1411AC8A0& field_18() const {
      return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_;
    }
    inline bool has_bit1() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool has_field_24() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint32 field_24() const { return field_24_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_1411ADC60* default_instance_;   // 0x0000000141E0F9B8
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_1411AC8A0* field_18_;   // 0x18
    char aUnknown020[0x24 - 0x20];
    ::google::protobuf::uint32 field_24_;   // 0x24
};

__forceinline int Message_1411ADC60::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .Message_1411AC8A0
    if (has_field_18()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_18());
    }

    // optional fixed32
    if (has_bit1()) {
      total_size += 1 + 4;
    }

    // optional uint32
    if (has_field_24()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_24());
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

// WireFormatLite::MessageSizeNoVirtual<Message_1411ADC60>, out of line in the image (verified body).
// 0x00000001411ADC60
__declspec(noinline) int MessageSize_1411ADC60(const Message_1411ADC60& value)
{
  return ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(value.Message_1411ADC60::ByteSize());
}

}  // namespace

namespace google {
namespace protobuf {
namespace internal {
template <>
inline int WireFormatLite::MessageSizeNoVirtual<Message_1411ADC60>(const Message_1411ADC60& value)
{
  return MessageSize_1411ADC60(value);
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1411AAA20 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x00000001411AAA20
};

class Message_1411F5A20 : public ::google::protobuf::Message
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_14118E1C0& field1() const {
      return field1_ != NULL ? *field1_ : *default_instance_->field1_;
    }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const Message_14118E1C0& field2() const {
      return field2_ != NULL ? *field2_ : *default_instance_->field2_;
    }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const Message_1411ADC60& field3() const {
      return field3_ != NULL ? *field3_ : *default_instance_->field3_;
    }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const Message_1411AAA20& field4() const {
      return field4_ != NULL ? *field4_ : *default_instance_->field4_;
    }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    int ByteSize() const;
    static Message_1411F5A20* default_instance_;   // 0x0000000141E0FC90
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_14118E1C0* field1_;   // 0x18
    Message_14118E1C0* field2_;   // 0x20
    Message_1411ADC60* field3_;   // 0x28
    Message_1411AAA20* field4_;   // 0x30
};

// 0x00000001411F5A20
int Message_1411F5A20::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .Message_14118E1C0 field1 = 1;
    if (has_field1()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field1());
    }

    // optional .Message_14118E1C0 field2 = 2;
    if (has_field2()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field2());
    }

    // optional .Message_1411ADC60 field3 = 3;
    if (has_field3()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field3());
    }

    // optional .Message_1411AAA20 field4 = 4;
    if (has_field4()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(
          this->field4().Message_1411AAA20::ByteSize());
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
