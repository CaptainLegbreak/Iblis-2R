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

class Message_140716460_18 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint64 field_18() const { return field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint64 field_20() const { return field_20_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::string& field_28() const { return *field_28_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint64 field_18_;   // 0x18
    ::google::protobuf::uint64 field_20_;   // 0x20
    ::google::protobuf::string* field_28_;   // 0x28
};

// sized inline: LTCG inlined this message's ByteSize
__forceinline int Message_140716460_18::ByteSize() const {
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

    // optional string
    if (has_field_28()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_28());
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

class Object_14074FD50 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x00000001407504D0
};

namespace google {
namespace protobuf {
namespace internal {
template <>
__forceinline int WireFormatLite::MessageSizeNoVirtual<Object_14074FD50>(const Object_14074FD50& value) {
  return LengthDelimitedSize(value.Object_14074FD50::ByteSize());
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1407569E0 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x00000001407569E0
};

namespace google {
namespace protobuf {
namespace internal {
template <>
__forceinline int WireFormatLite::MessageSizeNoVirtual<Message_1407569E0>(const Message_1407569E0& value) {
  return LengthDelimitedSize(value.Message_1407569E0::ByteSize());
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1407185E0 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_1407185E0>(const Message_1407185E0& value);   // 0x00000001407185E0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_140718670 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_140718670>(const Message_140718670& value);   // 0x0000000140718670
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Object_14074A230 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x000000014074B470
};

namespace google {
namespace protobuf {
namespace internal {
template <>
__forceinline int WireFormatLite::MessageSizeNoVirtual<Object_14074A230>(const Object_14074A230& value) {
  return LengthDelimitedSize(value.Object_14074A230::ByteSize());
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Object_1407510D0 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x00000001407517F0
};

namespace google {
namespace protobuf {
namespace internal {
template <>
__forceinline int WireFormatLite::MessageSizeNoVirtual<Object_1407510D0>(const Object_1407510D0& value) {
  return LengthDelimitedSize(value.Object_1407510D0::ByteSize());
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1407187B0 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_1407187B0>(const Message_1407187B0& value);   // 0x00000001407187B0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1407188E0 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_1407188E0>(const Message_1407188E0& value);   // 0x00000001407188E0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Object_14074D530 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x000000014074EA10
};

namespace google {
namespace protobuf {
namespace internal {
template <>
__forceinline int WireFormatLite::MessageSizeNoVirtual<Object_14074D530>(const Object_14074D530& value) {
  return LengthDelimitedSize(value.Object_14074D530::ByteSize());
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Object_1407532A0 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x0000000140753A50
};

namespace google {
namespace protobuf {
namespace internal {
template <>
__forceinline int WireFormatLite::MessageSizeNoVirtual<Object_1407532A0>(const Object_1407532A0& value) {
  return LengthDelimitedSize(value.Object_1407532A0::ByteSize());
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1407189B0 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_1407189B0>(const Message_1407189B0& value);   // 0x00000001407189B0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_140716460 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_140716460_18& field_18(const Message_140716460* default_instance) const {
      return field_18_ != NULL ? *field_18_ : *default_instance->field_18_;
    }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const Object_140748C30& field_20(const Message_140716460* default_instance) const {
      return field_20_ != NULL ? *field_20_ : *default_instance->field_20_;
    }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const Object_14074FD50& field_28(const Message_140716460* default_instance) const {
      return field_28_ != NULL ? *field_28_ : *default_instance->field_28_;
    }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const Message_1407569E0& field_30(const Message_140716460* default_instance) const {
      return field_30_ != NULL ? *field_30_ : *default_instance->field_30_;
    }
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const Message_1407185E0& field_38(const Message_140716460* default_instance) const {
      return field_38_ != NULL ? *field_38_ : *default_instance->field_38_;
    }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline const Message_140718670& field_40(const Message_140716460* default_instance) const {
      return field_40_ != NULL ? *field_40_ : *default_instance->field_40_;
    }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline const Object_14074A230& field_48(const Message_140716460* default_instance) const {
      return field_48_ != NULL ? *field_48_ : *default_instance->field_48_;
    }
    inline bool has_field_50() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline const Object_1407510D0& field_50(const Message_140716460* default_instance) const {
      return field_50_ != NULL ? *field_50_ : *default_instance->field_50_;
    }
    inline bool has_field_58() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline const Message_1407187B0& field_58(const Message_140716460* default_instance) const {
      return field_58_ != NULL ? *field_58_ : *default_instance->field_58_;
    }
    inline bool has_field_60() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline const Message_1407188E0& field_60(const Message_140716460* default_instance) const {
      return field_60_ != NULL ? *field_60_ : *default_instance->field_60_;
    }
    inline bool has_field_68() const { return (_has_bits_[0] & 0x00000400u) != 0; }
    inline const Object_14074D530& field_68(const Message_140716460* default_instance) const {
      return field_68_ != NULL ? *field_68_ : *default_instance->field_68_;
    }
    inline bool has_field_70() const { return (_has_bits_[0] & 0x00000800u) != 0; }
    inline const Object_1407532A0& field_70(const Message_140716460* default_instance) const {
      return field_70_ != NULL ? *field_70_ : *default_instance->field_70_;
    }
    inline bool has_field_78() const { return (_has_bits_[0] & 0x00001000u) != 0; }
    inline const Message_1407189B0& field_78(const Message_140716460* default_instance) const {
      return field_78_ != NULL ? *field_78_ : *default_instance->field_78_;
    }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_140716460* default_instance_;   // 0x0000000141DDCD18
    int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_140716460_18* field_18_;   // 0x18
    Object_140748C30* field_20_;   // 0x20
    Object_14074FD50* field_28_;   // 0x28
    Message_1407569E0* field_30_;   // 0x30
    Message_1407185E0* field_38_;   // 0x38
    Message_140718670* field_40_;   // 0x40
    Object_14074A230* field_48_;   // 0x48
    Object_1407510D0* field_50_;   // 0x50
    Message_1407187B0* field_58_;   // 0x58
    Message_1407188E0* field_60_;   // 0x60
    Object_14074D530* field_68_;   // 0x68
    Object_1407532A0* field_70_;   // 0x70
    Message_1407189B0* field_78_;   // 0x78
};

// 0x0000000140716460
int Message_140716460::ByteSize() const {
  int total_size = 0;

  // read once for the function, as the image does (LTCG)
  const Message_140716460* default_instance = default_instance_;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .Message_140716460_18
    if (has_field_18()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(
          this->field_18(default_instance).Message_140716460_18::ByteSize());
    }

    // optional .Object_140748C30
    if (has_field_20()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_20(default_instance));
    }

    // optional .Object_14074FD50
    if (has_field_28()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_28(default_instance));
    }

    // optional .Message_1407569E0
    if (has_field_30()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_30(default_instance));
    }

    // optional .Message_1407185E0
    if (has_field_38()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_38(default_instance));
    }

    // optional .Message_140718670
    if (has_field_40()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_40(default_instance));
    }

    // optional .Object_14074A230
    if (has_field_48()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_48(default_instance));
    }

    // optional .Object_1407510D0
    if (has_field_50()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_50(default_instance));
    }

  }
  if (_has_bits_[8 / 32] & (0xffu << (8 % 32))) {
    // optional .Message_1407187B0
    if (has_field_58()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_58(default_instance));
    }

    // optional .Message_1407188E0
    if (has_field_60()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_60(default_instance));
    }

    // optional .Object_14074D530
    if (has_field_68()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_68(default_instance));
    }

    // optional .Object_1407532A0
    if (has_field_70()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_70(default_instance));
    }

    // optional .Message_1407189B0
    if (has_field_78()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_78(default_instance));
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
