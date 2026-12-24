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

class Message_1410F9A60_78 : public ::google::protobuf::Message
{
public:
    inline int field_18_size() const { return field_18_.size(); }
    inline ::google::protobuf::uint64 field_18(int index) const { return field_18_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::RepeatedField< ::google::protobuf::uint64 > field_18_;   // 0x18
    mutable int _field_18_cached_byte_size_;   // 0x28
};

// sized inline: LTCG inlined this message's ByteSize
__forceinline int Message_1410F9A60_78::ByteSize() const {
  int total_size = 0;

  // repeated uint64 [packed = true]
  {
    int data_size = 0;
    for (int i = 0; i < this->field_18_size(); i++) {
      data_size += ::google::protobuf::internal::WireFormatLite::UInt64Size(
        this->field_18(i));
    }
    if (data_size > 0) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(data_size);
    }
    GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
    _field_18_cached_byte_size_ = data_size;
    GOOGLE_SAFE_CONCURRENT_WRITES_END();
    total_size += data_size;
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

class Message_14110B6B0 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_14110B6B0>(const Message_14110B6B0& value);   // 0x000000014110B6B0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1410F9A60 : public ::google::protobuf::Message
{
public:
    inline bool has_bit1() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::string& field_30() const { return *field_30_; }
    inline bool has_field_3c() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint32 field_3c() const { return field_3c_; }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const ::google::protobuf::string& field_40() const { return *field_40_; }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline const ::google::protobuf::string& field_48() const { return *field_48_; }
    inline bool has_bit6() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline bool has_bit7() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline bool has_bit8() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline bool has_field_54() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline ::google::protobuf::int32 field_54() const { return field_54_; }
    inline bool has_field_58() const { return (_has_bits_[0] & 0x00000400u) != 0; }
    inline const ::google::protobuf::string& field_58() const { return *field_58_; }
    inline bool has_bit11() const { return (_has_bits_[0] & 0x00000800u) != 0; }
    inline bool has_bit12() const { return (_has_bits_[0] & 0x00001000u) != 0; }
    inline bool has_bit13() const { return (_has_bits_[0] & 0x00002000u) != 0; }
    inline bool has_field_60() const { return (_has_bits_[0] & 0x00004000u) != 0; }
    inline ::google::protobuf::uint32 field_60() const { return field_60_; }
    inline bool has_field_68() const { return (_has_bits_[0] & 0x00008000u) != 0; }
    inline const ::google::protobuf::string& field_68() const { return *field_68_; }
    inline bool has_field_70() const { return (_has_bits_[0] & 0x00010000u) != 0; }
    inline const ::google::protobuf::string& field_70() const { return *field_70_; }
    inline bool has_bit17() const { return (_has_bits_[0] & 0x00020000u) != 0; }
    inline bool has_field_78() const { return (_has_bits_[0] & 0x00040000u) != 0; }
    inline const Message_1410F9A60_78& field_78() const {
      return field_78_ != NULL ? *field_78_ : *default_instance_->field_78_;
    }
    inline int field_18_size() const { return field_18_.size(); }
    inline const Message_14110B6B0& field_18(int index) const { return field_18_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_1410F9A60* default_instance_;   // 0x0000000141D206D0
    int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::RepeatedPtrField< Message_14110B6B0 > field_18_;   // 0x18
    ::google::protobuf::string* field_30_;   // 0x30
    char aUnknown038[0x3C - 0x38];
    ::google::protobuf::uint32 field_3c_;   // 0x3C
    ::google::protobuf::string* field_40_;   // 0x40
    ::google::protobuf::string* field_48_;   // 0x48
    char aUnknown050[0x54 - 0x50];
    ::google::protobuf::int32 field_54_;   // 0x54
    ::google::protobuf::string* field_58_;   // 0x58
    ::google::protobuf::uint32 field_60_;   // 0x60
    ::google::protobuf::string* field_68_;   // 0x68
    ::google::protobuf::string* field_70_;   // 0x70
    Message_1410F9A60_78* field_78_;   // 0x78
};

// 0x00000001410F9A60
int Message_1410F9A60::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[1 / 32] & (0xffu << (1 % 32))) {
    // optional fixed32
    if (has_bit1()) {
      total_size += 1 + 4;
    }

    // optional string
    if (has_field_30()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_30());
    }

    // optional uint32
    if (has_field_3c()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_3c());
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

    // optional bool
    if (has_bit6()) {
      total_size += 1 + 1;
    }

    // optional bool
    if (has_bit7()) {
      total_size += 1 + 1;
    }

  }
  if (_has_bits_[8 / 32] & (0xffu << (8 % 32))) {
    // optional bool
    if (has_bit8()) {
      total_size += 1 + 1;
    }

    // optional int32
    if (has_field_54()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field_54());
    }

    // optional string
    if (has_field_58()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_58());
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
      total_size += 2 + 1;
    }

    // optional uint32
    if (has_field_60()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_60());
    }

    // optional string
    if (has_field_68()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_68());
    }

  }
  if (_has_bits_[16 / 32] & (0xffu << (16 % 32))) {
    // optional string
    if (has_field_70()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_70());
    }

    // optional bool
    if (has_bit17()) {
      total_size += 2 + 1;
    }

    // optional .Message_1410F9A60_78
    if (has_field_78()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(
          this->field_78().Message_1410F9A60_78::ByteSize());
    }

  }
  // repeated .Message_14110B6B0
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
