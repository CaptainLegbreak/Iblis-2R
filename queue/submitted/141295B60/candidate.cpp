// WireFormatLite::MessageSizeNoVirtual for a protobuf 2.6 generated message, out of line, with its ByteSize inlined
// as protoc 2.6.1 writes it (drafted by tools/pbdecode.py from the sizes the original gives each field).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"

class Message_141295F70 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_141295F70>(const Message_141295F70& value);   // 0x0000000141295F70
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141292630 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x0000000141292630
};

namespace google {
namespace protobuf {
namespace internal {
template <>
__forceinline int WireFormatLite::MessageSizeNoVirtual<Message_141292630>(const Message_141292630& value) {
  return LengthDelimitedSize(value.Message_141292630::ByteSize());
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141295830 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_141295830>(const Message_141295830& value);   // 0x0000000141295830
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141295910 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_141295910>(const Message_141295910& value);   // 0x0000000141295910
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141295A50 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_141295A50>(const Message_141295A50& value);   // 0x0000000141295A50
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141295CE0 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_141295CE0>(const Message_141295CE0& value);   // 0x0000000141295CE0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141295B60 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_141295F70& field_18() const {
      return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_;
    }
    inline bool has_bit1() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_141295B60* default_instance_;   // 0x0000000141E103A0
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_141295F70* field_18_;   // 0x18
    char aUnknown020[0x28 - 0x20];
    union { Message_141292630* case3_; Message_141295830* case4_; Message_141295910* case5_; Message_141295A50* case6_; Message_141295CE0* case7_; Message_141295A50* case8_; } union_28_;   // 0x28
    ::google::protobuf::uint32 union_28_case_;   // 0x30
};

__forceinline int Message_141295B60::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .Message_141295F70
    if (has_field_18()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_18());
    }

    // optional bool
    if (has_bit1()) {
      total_size += 1 + 1;
    }

  }
  switch (static_cast<int>(union_28_case_)) {
    // optional Message_141292630 = 3;
    case 3: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          *union_28_.case3_);
      break;
    }
    // optional Message_141295830 = 4;
    case 4: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          *union_28_.case4_);
      break;
    }
    // optional Message_141295910 = 5;
    case 5: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          *union_28_.case5_);
      break;
    }
    // optional Message_141295A50 = 6;
    case 6: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          *union_28_.case6_);
      break;
    }
    // optional Message_141295CE0 = 7;
    case 7: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          *union_28_.case7_);
      break;
    }
    // optional Message_141295A50 = 8;
    case 8: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          *union_28_.case8_);
      break;
    }
    case 0: {
      break;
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
// 0x0000000141295B60
int WireFormatLite::MessageSizeNoVirtual<Message_141295B60>(const Message_141295B60& value)
{
  return LengthDelimitedSize(value.Message_141295B60::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
