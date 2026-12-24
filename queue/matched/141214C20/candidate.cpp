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

class Message_141115460 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_141115460>(const Message_141115460& value);   // 0x0000000141115460
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141214C20_30 : public ::google::protobuf::Message
{
public:
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::int32 field_30() const { return field_30_; }
    inline int field_18_size() const { return field_18_.size(); }
    inline const Message_141115460& field_18(int index) const { return field_18_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::RepeatedPtrField< Message_141115460 > field_18_;   // 0x18
    ::google::protobuf::int32 field_30_;   // 0x30
};

// sized inline: LTCG inlined this message's ByteSize
__forceinline int Message_141214C20_30::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional int32
    if (has_field_30()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field_30());
    }

  }
  // repeated .Message_141115460
  total_size += 1 * this->field_18_size();
  for (int i = 0; i < this->field_18_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_18(i));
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

class Message_141214C20 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint32 field_18() const { return field_18_; }
    inline bool has_field_1c() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint32 field_1c() const { return field_1c_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::string& field_20() const { return *field_20_; }
    inline bool has_bit3() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline bool has_bit4() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline ::google::protobuf::uint32 field_40() const { return field_40_; }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline const Message_141214C20_30& field_30() const {
      return field_30_ != NULL ? *field_30_ : *default_instance_->field_30_;
    }
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline const ::google::protobuf::string& field_38() const { return *field_38_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_141214C20* default_instance_;   // 0x0000000141D21220
    int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint32 field_18_;   // 0x18
    ::google::protobuf::uint32 field_1c_;   // 0x1C
    ::google::protobuf::string* field_20_;   // 0x20
    char aUnknown028[0x30 - 0x28];
    Message_141214C20_30* field_30_;   // 0x30
    ::google::protobuf::string* field_38_;   // 0x38
    ::google::protobuf::uint32 field_40_;   // 0x40
};

// 0x0000000141214C20
int Message_141214C20::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint32
    if (has_field_18()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_18());
    }

    // optional uint32
    if (has_field_1c()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_1c());
    }

    // optional string
    if (has_field_20()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_20());
    }

    // optional fixed32
    if (has_bit3()) {
      total_size += 1 + 4;
    }

    // optional fixed32
    if (has_bit4()) {
      total_size += 1 + 4;
    }

    // optional uint32
    if (has_field_40()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_40());
    }

    // optional .Message_141214C20_30
    if (has_field_30()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(
          this->field_30().Message_141214C20_30::ByteSize());
    }

    // optional string
    if (has_field_38()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_38());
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
