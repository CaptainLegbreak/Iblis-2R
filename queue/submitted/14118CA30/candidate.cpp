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

class Message_14118CA30_60 : public ::google::protobuf::Message
{
public:
    inline bool has_bit0() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline bool has_bit1() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool has_bit2() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool has_bit3() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
};

// sized inline: LTCG inlined this message's ByteSize
__forceinline int Message_14118CA30_60::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional bool
    if (has_bit0()) {
      total_size += 1 + 1;
    }

    // optional bool
    if (has_bit1()) {
      total_size += 1 + 1;
    }

    // optional bool
    if (has_bit2()) {
      total_size += 1 + 1;
    }

    // optional bool
    if (has_bit3()) {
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

class Message_14118CA30 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field_18() const { return *field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field_20() const { return *field_20_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::string& field_28() const { return *field_28_; }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const ::google::protobuf::string& field_30() const { return *field_30_; }
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const ::google::protobuf::string& field_38() const { return *field_38_; }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline const ::google::protobuf::string& field_40() const { return *field_40_; }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline const ::google::protobuf::string& field_48() const { return *field_48_; }
    inline bool has_field_50() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline ::google::protobuf::uint32 field_50() const { return field_50_; }
    inline bool has_field_54() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline ::google::protobuf::uint32 field_54() const { return field_54_; }
    inline bool has_bit9() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline bool has_bit10() const { return (_has_bits_[0] & 0x00000400u) != 0; }
    inline bool has_bit11() const { return (_has_bits_[0] & 0x00000800u) != 0; }
    inline bool has_bit12() const { return (_has_bits_[0] & 0x00001000u) != 0; }
    inline bool has_bit13() const { return (_has_bits_[0] & 0x00002000u) != 0; }
    inline bool has_bit14() const { return (_has_bits_[0] & 0x00004000u) != 0; }
    inline bool has_field_60() const { return (_has_bits_[0] & 0x00008000u) != 0; }
    inline const Message_14118CA30_60& field_60() const {
      return field_60_ != NULL ? *field_60_ : *default_instance_->field_60_;
    }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_14118CA30* default_instance_;   // 0x0000000141E0F820
    int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_18_;   // 0x18
    ::google::protobuf::string* field_20_;   // 0x20
    ::google::protobuf::string* field_28_;   // 0x28
    ::google::protobuf::string* field_30_;   // 0x30
    ::google::protobuf::string* field_38_;   // 0x38
    ::google::protobuf::string* field_40_;   // 0x40
    ::google::protobuf::string* field_48_;   // 0x48
    ::google::protobuf::uint32 field_50_;   // 0x50
    ::google::protobuf::uint32 field_54_;   // 0x54
    char aUnknown058[0x60 - 0x58];
    Message_14118CA30_60* field_60_;   // 0x60
};

// 0x000000014118CA30
int Message_14118CA30::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional string
    if (has_field_18()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_18());
    }

    // optional string
    if (has_field_20()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_20());
    }

    // optional string
    if (has_field_28()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_28());
    }

    // optional string
    if (has_field_30()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_30());
    }

    // optional string
    if (has_field_38()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_38());
    }

    // optional string
    if (has_field_40()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_40());
    }

    // optional string
    if (has_field_48()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_48());
    }

    // optional uint32
    if (has_field_50()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_50());
    }

  }
  if (_has_bits_[8 / 32] & (0xffu << (8 % 32))) {
    // optional uint32
    if (has_field_54()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_54());
    }

    // optional bool
    if (has_bit9()) {
      total_size += 1 + 1;
    }

    // optional bool
    if (has_bit10()) {
      total_size += 1 + 1;
    }

    // optional bool
    if (has_bit11()) {
      total_size += 1 + 1;
    }

    // optional bool
    if (has_bit12()) {
      total_size += 1 + 1;
    }

    // optional bool
    if (has_bit13()) {
      total_size += 1 + 1;
    }

    // optional bool
    if (has_bit14()) {
      total_size += 1 + 1;
    }

    // optional .Message_14118CA30_60
    if (has_field_60()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(
          this->field_60().Message_14118CA30_60::ByteSize());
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
