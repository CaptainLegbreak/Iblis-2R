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

class Message_141109CA0 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_141109CA0>(const Message_141109CA0& value);   // 0x0000000141109CA0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1411295A0 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_1411295A0>(const Message_1411295A0& value);   // 0x00000001411295A0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141128600 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_141128600>(const Message_141128600& value);   // 0x0000000141128600
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141163110_28 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field_18() const { return *field_18_; }
    inline int field_20_size() const { return field_20_.size(); }
    inline const Message_141128600& field_20(int index) const { return field_20_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_18_;   // 0x18
    ::google::protobuf::RepeatedPtrField< Message_141128600 > field_20_;   // 0x20
};

// sized inline: LTCG inlined this message's ByteSize
__forceinline int Message_141163110_28::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional string
    if (has_field_18()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_18());
    }

  }
  // repeated .Message_141128600
  total_size += 1 * this->field_20_size();
  for (int i = 0; i < this->field_20_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_20(i));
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

class Message_141163110 : public ::google::protobuf::Message
{
public:
    static inline bool has_field_18(::google::protobuf::uint32 has_bits) { return (has_bits & 0x00000001u) != 0; }
    inline const Message_141109CA0& field_18(const Message_141163110* default_instance) const {
      return field_18_ != NULL ? *field_18_ : *default_instance->field_18_;
    }
    static inline bool has_field_20(::google::protobuf::uint32 has_bits) { return (has_bits & 0x00000002u) != 0; }
    inline const Message_1411295A0& field_20(const Message_141163110* default_instance) const {
      return field_20_ != NULL ? *field_20_ : *default_instance->field_20_;
    }
    static inline bool has_field_28(::google::protobuf::uint32 has_bits) { return (has_bits & 0x00000004u) != 0; }
    inline const Message_141163110_28& field_28(const Message_141163110* default_instance) const {
      return field_28_ != NULL ? *field_28_ : *default_instance->field_28_;
    }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_141163110* default_instance_;   // 0x0000000141D20B48
    int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_141109CA0* field_18_;   // 0x18
    Message_1411295A0* field_20_;   // 0x20
    Message_141163110_28* field_28_;   // 0x28
};

// 0x0000000141163110
int Message_141163110::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    ::google::protobuf::uint32 has_bits = _has_bits_[0];
    // read once for the group, as the image does (LTCG)
    const Message_141163110* default_instance = default_instance_;
    // optional .Message_141109CA0
    if (has_field_18(has_bits)) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_18(default_instance));
      has_bits = _has_bits_[0];
    }

    // optional .Message_1411295A0
    if (has_field_20(has_bits)) {
      const int size = ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_20(default_instance));
      has_bits = _has_bits_[0];
      default_instance = default_instance_;   // again, behind this call, as the image does
      total_size += 1 + size;
    }

    // optional .Message_141163110_28
    if (has_field_28(has_bits)) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(
          this->field_28(default_instance).Message_141163110_28::ByteSize());
      has_bits = _has_bits_[0];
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
