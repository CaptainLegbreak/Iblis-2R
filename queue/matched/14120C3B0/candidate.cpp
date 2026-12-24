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

class Message_14120DAE0 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x000000014120DAE0
};

namespace google {
namespace protobuf {
namespace internal {
template <>
__forceinline int WireFormatLite::MessageSizeNoVirtual<Message_14120DAE0>(const Message_14120DAE0& value) {
  return LengthDelimitedSize(value.Message_14120DAE0::ByteSize());
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141210CE0 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_141210CE0>(const Message_141210CE0& value);   // 0x0000000141210CE0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141210DC0 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_141210DC0>(const Message_141210DC0& value);   // 0x0000000141210DC0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141210F00 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_141210F00>(const Message_141210F00& value);   // 0x0000000141210F00
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141211010 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_141211010>(const Message_141211010& value);   // 0x0000000141211010
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_14120C3B0_18_6 : public ::google::protobuf::Message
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
__forceinline int Message_14120C3B0_18_6::ByteSize() const {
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

class Message_141211190 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_141211190>(const Message_141211190& value);   // 0x0000000141211190
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_14120C3B0 : public ::google::protobuf::Message
{
public:
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    union { Message_14120DAE0* case1_; Message_141210CE0* case2_; Message_141210DC0* case3_; Message_141210F00* case4_; Message_141211010* case5_; Message_14120C3B0_18_6* case6_; Message_141211190* case7_; Message_141210F00* case8_; } union_18_;   // 0x18
    ::google::protobuf::uint32 union_18_case_;   // 0x20
};

// 0x000000014120C3B0
int Message_14120C3B0::ByteSize() const {
  int total_size = 0;

  switch (static_cast<int>(union_18_case_)) {
    // optional Message_14120DAE0 = 1;
    case 1: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          *union_18_.case1_);
      break;
    }
    // optional Message_141210CE0 = 2;
    case 2: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          *union_18_.case2_);
      break;
    }
    // optional Message_141210DC0 = 3;
    case 3: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          *union_18_.case3_);
      break;
    }
    // optional Message_141210F00 = 4;
    case 4: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          *union_18_.case4_);
      break;
    }
    // optional Message_141211010 = 5;
    case 5: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          *union_18_.case5_);
      break;
    }
    // optional Message_14120C3B0_18_6 = 6;
    case 6: {
      total_size += 1 +
        LengthDelimitedSizeInline(
          union_18_.case6_->Message_14120C3B0_18_6::ByteSize());
      break;
    }
    // optional Message_141211190 = 7;
    case 7: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          *union_18_.case7_);
      break;
    }
    // optional Message_141210F00 = 8;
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
