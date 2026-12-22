// A protobuf 2.6 generated message's ByteSize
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

// WireFormatLite::LengthDelimitedSize, which our inliner would leave a call where the image has it inlined
static __forceinline int LengthDelimitedSizeInline(int length) {
  return ::google::protobuf::io::CodedOutputStream::VarintSize32(length) + length;
}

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

class Message_141295B60 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_141295B60>(const Message_141295B60& value);   // 0x0000000141295B60
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141290F00_18_6 : public ::google::protobuf::Message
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

// sized inline: LTCG inlined this message's ByteSize
__forceinline int Message_141290F00_18_6::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional bool
    if (has_bit0()) {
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

class Message_141290F00 : public ::google::protobuf::Message
{
public:
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    union { Message_141292630* case1_; Message_141295830* case2_; Message_141295910* case3_; Message_141295A50* case4_; Message_141295B60* case5_; Message_141290F00_18_6* case6_; Message_141295CE0* case7_; Message_141295A50* case8_; } union_18_;   // 0x18
    ::google::protobuf::uint32 union_18_case_;   // 0x20
};

// 0x0000000141290F00
int Message_141290F00::ByteSize() const {
  int total_size = 0;

  switch (static_cast<int>(union_18_case_)) {
    // optional Message_141292630 = 1;
    case 1: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          *union_18_.case1_);
      break;
    }
    // optional Message_141295830 = 2;
    case 2: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          *union_18_.case2_);
      break;
    }
    // optional Message_141295910 = 3;
    case 3: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          *union_18_.case3_);
      break;
    }
    // optional Message_141295A50 = 4;
    case 4: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          *union_18_.case4_);
      break;
    }
    // optional Message_141295B60 = 5;
    case 5: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          *union_18_.case5_);
      break;
    }
    // optional Message_141290F00_18_6 = 6;
    case 6: {
      total_size += 1 +
        LengthDelimitedSizeInline(
          union_18_.case6_->Message_141290F00_18_6::ByteSize());
      break;
    }
    // optional Message_141295CE0 = 7;
    case 7: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          *union_18_.case7_);
      break;
    }
    // optional Message_141295A50 = 8;
    case 8: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          *union_18_.case8_);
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
