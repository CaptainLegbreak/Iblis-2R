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

class Message_141170710 : public ::google::protobuf::Message
{
public:
    static inline bool has_field_18(::google::protobuf::uint32 has_bits) { return (has_bits & 0x00000001u) != 0; }
    inline const Message_141109CA0& field_18(const Message_141170710* default_instance) const {
      return field_18_ != NULL ? *field_18_ : *default_instance->field_18_;
    }
    static inline bool has_field_20(::google::protobuf::uint32 has_bits) { return (has_bits & 0x00000002u) != 0; }
    inline const Message_141109CA0& field_20(const Message_141170710* default_instance) const {
      return field_20_ != NULL ? *field_20_ : *default_instance->field_20_;
    }
    static inline bool has_field_28(::google::protobuf::uint32 has_bits) { return (has_bits & 0x00000004u) != 0; }
    inline const Message_1411295A0& field_28(const Message_141170710* default_instance) const {
      return field_28_ != NULL ? *field_28_ : *default_instance->field_28_;
    }
    static inline bool has_field_30(::google::protobuf::uint32 has_bits) { return (has_bits & 0x00000008u) != 0; }
    inline const Message_141109CA0& field_30(const Message_141170710* default_instance) const {
      return field_30_ != NULL ? *field_30_ : *default_instance->field_30_;
    }
    static inline bool has_field_38(::google::protobuf::uint32 has_bits) { return (has_bits & 0x00000010u) != 0; }
    inline ::google::protobuf::uint64 field_38() const { return field_38_; }
    static inline bool has_field_40(::google::protobuf::uint32 has_bits) { return (has_bits & 0x00000020u) != 0; }
    inline ::google::protobuf::int32 field_40() const { return field_40_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_141170710* default_instance_;   // 0x0000000141D20A68
    int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_141109CA0* field_18_;   // 0x18
    Message_141109CA0* field_20_;   // 0x20
    Message_1411295A0* field_28_;   // 0x28
    Message_141109CA0* field_30_;   // 0x30
    ::google::protobuf::uint64 field_38_;   // 0x38
    ::google::protobuf::int32 field_40_;   // 0x40
};

// 0x0000000141170710
int Message_141170710::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    ::google::protobuf::uint32 has_bits = _has_bits_[0];
    // read once for the group, as the image does (LTCG)
    const Message_141170710* default_instance = default_instance_;
    // optional .Message_141109CA0
    if (has_field_18(has_bits)) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_18(default_instance));
      has_bits = _has_bits_[0];
    }

    // optional .Message_141109CA0
    if (has_field_20(has_bits)) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_20(default_instance));
      has_bits = _has_bits_[0];
    }

    // optional .Message_1411295A0
    if (has_field_28(has_bits)) {
      const int size = ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_28(default_instance));
      has_bits = _has_bits_[0];
      default_instance = default_instance_;   // again, behind this call, as the image does
      total_size += 1 + size;
    }

    // optional .Message_141109CA0
    if (has_field_30(has_bits)) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_30(default_instance));
      has_bits = _has_bits_[0];
    }

    // optional uint64
    if (has_field_38(has_bits)) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field_38());
    }

    // optional int32
    if (has_field_40(has_bits)) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field_40());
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
