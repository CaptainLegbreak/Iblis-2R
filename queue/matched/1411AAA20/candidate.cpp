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

class Message_1411AE4A0 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_1411AE4A0>(const Message_1411AE4A0& value);   // 0x00000001411AE4A0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1411A74D0 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x00000001411A74D0
};

class Message_1411AE1E0 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_1411AE1E0>(const Message_1411AE1E0& value);   // 0x00000001411AE1E0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1411AAA20 : public ::google::protobuf::Message
{
public:
    inline bool has_bit0() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const Message_1411AE4A0& field_20() const {
      return field_20_ != NULL ? *field_20_ : *default_instance_->field_20_;
    }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const Message_1411AE4A0& field_28() const {
      return field_28_ != NULL ? *field_28_ : *default_instance_->field_28_;
    }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const Message_1411A74D0& field_30() const {
      return field_30_ != NULL ? *field_30_ : *default_instance_->field_30_;
    }
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const Message_1411AE1E0& field_38() const {
      return field_38_ != NULL ? *field_38_ : *default_instance_->field_38_;
    }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline ::google::protobuf::uint64 field_40() const { return field_40_; }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline ::google::protobuf::uint64 field_48() const { return field_48_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_1411AAA20* default_instance_;   // 0x0000000141E0F9A8
    int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    char aUnknown018[0x20 - 0x18];
    Message_1411AE4A0* field_20_;   // 0x20
    Message_1411AE4A0* field_28_;   // 0x28
    Message_1411A74D0* field_30_;   // 0x30
    Message_1411AE1E0* field_38_;   // 0x38
    ::google::protobuf::uint64 field_40_;   // 0x40
    ::google::protobuf::uint64 field_48_;   // 0x48
};

// 0x00000001411AAA20
int Message_1411AAA20::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional fixed64
    if (has_bit0()) {
      total_size += 1 + 8;
    }

    // optional .Message_1411AE4A0
    if (has_field_20()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_20());
    }

    // optional .Message_1411AE4A0
    if (has_field_28()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_28());
    }

    // optional .Message_1411A74D0
    if (has_field_30()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_30());
    }

    // optional .Message_1411AE1E0
    if (has_field_38()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_38());
    }

    // optional uint64
    if (has_field_40()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field_40());
    }

    // optional uint64
    if (has_field_48()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field_48());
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
