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

class Object_140748C30 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x0000000140749520
};

namespace google {
namespace protobuf {
namespace internal {
template <>
__forceinline int WireFormatLite::MessageSizeNoVirtual<Object_140748C30>(const Object_140748C30& value) {
  return LengthDelimitedSize(value.Object_140748C30::ByteSize());
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_140731170_20 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint64 field_18() const { return field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint64 field_20() const { return field_20_; }
    inline bool has_bit2() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint64 field_18_;   // 0x18
    ::google::protobuf::uint64 field_20_;   // 0x20
};

// sized inline: LTCG inlined this message's ByteSize
__forceinline int Message_140731170_20::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint64
    if (has_field_18()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field_18());
    }

    // optional uint64
    if (has_field_20()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field_20());
    }

    // optional bool
    if (has_bit2()) {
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

class Message_140725350 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_140725350>(const Message_140725350& value);   // 0x0000000140725350
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1407254D0 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_1407254D0>(const Message_1407254D0& value);   // 0x00000001407254D0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Object_14073D6E0 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x000000014073DF70
};

namespace google {
namespace protobuf {
namespace internal {
template <>
__forceinline int WireFormatLite::MessageSizeNoVirtual<Object_14073D6E0>(const Object_14073D6E0& value) {
  return LengthDelimitedSize(value.Object_14073D6E0::ByteSize());
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1407408A0 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x00000001407408A0
};

namespace google {
namespace protobuf {
namespace internal {
template <>
__forceinline int WireFormatLite::MessageSizeNoVirtual<Message_1407408A0>(const Message_1407408A0& value) {
  return LengthDelimitedSize(value.Message_1407408A0::ByteSize());
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_14075FCA0 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x000000014075FCA0
};

namespace google {
namespace protobuf {
namespace internal {
template <>
__forceinline int WireFormatLite::MessageSizeNoVirtual<Message_14075FCA0>(const Message_14075FCA0& value) {
  return LengthDelimitedSize(value.Message_14075FCA0::ByteSize());
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1407255D0 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_1407255D0>(const Message_1407255D0& value);   // 0x00000001407255D0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_140731170 : public ::google::protobuf::Message
{
public:
    static inline bool has_field_18(::google::protobuf::uint32 has_bits) { return (has_bits & 0x00000001u) != 0; }
    inline const Object_140748C30& field_18(const Message_140731170* default_instance) const {
      return field_18_ != NULL ? *field_18_ : *default_instance->field_18_;
    }
    static inline bool has_field_20(::google::protobuf::uint32 has_bits) { return (has_bits & 0x00000002u) != 0; }
    inline const Message_140731170_20& field_20(const Message_140731170* default_instance) const {
      return field_20_ != NULL ? *field_20_ : *default_instance->field_20_;
    }
    static inline bool has_field_40(::google::protobuf::uint32 has_bits) { return (has_bits & 0x00000008u) != 0; }
    inline const Message_140725350& field_40(const Message_140731170* default_instance) const {
      return field_40_ != NULL ? *field_40_ : *default_instance->field_40_;
    }
    static inline bool has_field_48(::google::protobuf::uint32 has_bits) { return (has_bits & 0x00000010u) != 0; }
    inline const Message_1407254D0& field_48(const Message_140731170* default_instance) const {
      return field_48_ != NULL ? *field_48_ : *default_instance->field_48_;
    }
    static inline bool has_field_50(::google::protobuf::uint32 has_bits) { return (has_bits & 0x00000020u) != 0; }
    inline const Object_14073D6E0& field_50(const Message_140731170* default_instance) const {
      return field_50_ != NULL ? *field_50_ : *default_instance->field_50_;
    }
    static inline bool has_field_58(::google::protobuf::uint32 has_bits) { return (has_bits & 0x00000040u) != 0; }
    inline const Message_1407408A0& field_58(const Message_140731170* default_instance) const {
      return field_58_ != NULL ? *field_58_ : *default_instance->field_58_;
    }
    static inline bool has_field_60(::google::protobuf::uint32 has_bits) { return (has_bits & 0x00000080u) != 0; }
    inline const Message_14075FCA0& field_60(const Message_140731170* default_instance) const {
      return field_60_ != NULL ? *field_60_ : *default_instance->field_60_;
    }
    inline int field_28_size() const { return field_28_.size(); }
    inline const Message_1407255D0& field_28(int index) const { return field_28_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_140731170* default_instance_;   // 0x0000000141DDCDB8
    int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Object_140748C30* field_18_;   // 0x18
    Message_140731170_20* field_20_;   // 0x20
    ::google::protobuf::RepeatedPtrField< Message_1407255D0 > field_28_;   // 0x28
    Message_140725350* field_40_;   // 0x40
    Message_1407254D0* field_48_;   // 0x48
    Object_14073D6E0* field_50_;   // 0x50
    Message_1407408A0* field_58_;   // 0x58
    Message_14075FCA0* field_60_;   // 0x60
};

// 0x0000000140731170
int Message_140731170::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    ::google::protobuf::uint32 has_bits = _has_bits_[0];
    // read once for the group, as the image does (LTCG)
    const Message_140731170* default_instance = default_instance_;
    // optional .Object_140748C30
    if (has_field_18(has_bits)) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_18(default_instance));
      has_bits = _has_bits_[0];
    }

    // optional .Message_140731170_20
    if (has_field_20(has_bits)) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(
          this->field_20(default_instance).Message_140731170_20::ByteSize());
      has_bits = _has_bits_[0];
    }

    // optional .Message_140725350
    if (has_field_40(has_bits)) {
      const int size = ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_40(default_instance));
      has_bits = _has_bits_[0];
      default_instance = default_instance_;   // again, behind this call, as the image does
      total_size += 1 + size;
    }

    // optional .Message_1407254D0
    if (has_field_48(has_bits)) {
      const int size = ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_48(default_instance));
      has_bits = _has_bits_[0];
      default_instance = default_instance_;   // again, behind this call, as the image does
      total_size += 1 + size;
    }

    // optional .Object_14073D6E0
    if (has_field_50(has_bits)) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_50(default_instance));
      has_bits = _has_bits_[0];
    }

    // optional .Message_1407408A0
    if (has_field_58(has_bits)) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_58(default_instance));
      has_bits = _has_bits_[0];
    }

    // optional .Message_14075FCA0
    if (has_field_60(has_bits)) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_60(default_instance));
      has_bits = _has_bits_[0];
    }

  }
  // repeated .Message_1407255D0
  total_size += 1 * this->field_28_size();
  for (int i = 0; i < this->field_28_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_28(i));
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
