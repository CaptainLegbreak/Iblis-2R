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

class Message_141211420 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_141211420>(const Message_141211420& value);   // 0x0000000141211420
}  // namespace internal
}  // namespace protobuf
}  // namespace google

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

class Message_141211010 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_141211420& field_18() const {
      return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_;
    }
    inline bool has_bit1() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_141211010* default_instance_;   // 0x0000000141D21198
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_141211420* field_18_;   // 0x18
    char aUnknown020[0x28 - 0x20];
    union { Message_14120DAE0* case3_; Message_141210CE0* case4_; Message_141210DC0* case5_; Message_141210F00* case6_; Message_141211190* case7_; Message_141210F00* case8_; } union_28_;   // 0x28
    ::google::protobuf::uint32 union_28_case_;   // 0x30
};

__forceinline int Message_141211010::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .Message_141211420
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
    // optional Message_14120DAE0 = 3;
    case 3: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          *union_28_.case3_);
      break;
    }
    // optional Message_141210CE0 = 4;
    case 4: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          *union_28_.case4_);
      break;
    }
    // optional Message_141210DC0 = 5;
    case 5: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          *union_28_.case5_);
      break;
    }
    // optional Message_141210F00 = 6;
    case 6: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          *union_28_.case6_);
      break;
    }
    // optional Message_141211190 = 7;
    case 7: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          *union_28_.case7_);
      break;
    }
    // optional Message_141210F00 = 8;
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
// 0x0000000141211010
int WireFormatLite::MessageSizeNoVirtual<Message_141211010>(const Message_141211010& value)
{
  return LengthDelimitedSize(value.Message_141211010::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
