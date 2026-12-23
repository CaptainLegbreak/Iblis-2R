// A protobuf 2.6.1 lite message's ByteSize (unknown fields kept as a string)
// as protoc 2.6.1 writes it (drafted from its own code from the sizes the original gives each field).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format_ltcg.h"

class Message_1413D4960_48 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field_38() const { return *field_38_; }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field_40() const { return *field_40_; }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_38_;   // 0x38
    ::google::protobuf::string* field_40_;   // 0x40
};

// sized inline: LTCG inlined this message's ByteSize
__forceinline int Message_1413D4960_48::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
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

  }
  total_size += unknown_fields().size();

  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}

class Message_1413DFCD0 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field_38() const { return *field_38_; }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint32 field_40() const { return field_40_; }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_38_;   // 0x38
    ::google::protobuf::uint32 field_40_;   // 0x40
};

__forceinline int Message_1413DFCD0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional string
    if (has_field_38()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_38());
    }

    // optional uint32
    if (has_field_40()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_40());
    }

  }
  total_size += unknown_fields().size();

  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}

namespace {

// WireFormatLite::MessageSizeNoVirtual<Message_1413DFCD0>, out of line in the image; defined here so its registers are known, as LTCG knew them.
// 0x00000001413DFCD0
__declspec(noinline) int MessageSize_1413DFCD0(const Message_1413DFCD0& value)
{
    return ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(value.Message_1413DFCD0::ByteSize());
}

}  // namespace

class Message_1413D4960 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field_38() const { return *field_38_; }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field_40() const { return *field_40_; }
    inline bool has_field_60() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const ::google::protobuf::string& field_60() const { return *field_60_; }
    inline bool has_field_80() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline ::google::protobuf::uint32 field_80() const { return field_80_; }
    inline bool has_field_84() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline ::google::protobuf::uint32 field_84() const { return field_84_; }
    inline bool has_field_90() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline ::google::protobuf::uint32 field_90() const { return field_90_; }
    inline bool has_field_88() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline const ::google::protobuf::string& field_88() const { return *field_88_; }
    inline bool has_field_98() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline const ::google::protobuf::string& field_98() const { return *field_98_; }
    inline bool has_bit10() const { return (_has_bits_[0] & 0x00000400u) != 0; }
    inline bool has_field_a0() const { return (_has_bits_[0] & 0x00000800u) != 0; }
    inline ::google::protobuf::uint32 field_a0() const { return field_a0_; }
    inline int field_48_size() const { return field_48_.size(); }
    inline const Message_1413D4960_48& field_48(int index) const { return field_48_.Get(index); }
    inline int field_68_size() const { return field_68_.size(); }
    inline const Message_1413DFCD0& field_68(int index) const { return field_68_.Get(index); }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    int ByteSize() const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_38_;   // 0x38
    ::google::protobuf::string* field_40_;   // 0x40
    ::google::protobuf::RepeatedPtrField< Message_1413D4960_48 > field_48_;   // 0x48
    ::google::protobuf::string* field_60_;   // 0x60
    ::google::protobuf::RepeatedPtrField< Message_1413DFCD0 > field_68_;   // 0x68
    ::google::protobuf::uint32 field_80_;   // 0x80
    ::google::protobuf::uint32 field_84_;   // 0x84
    ::google::protobuf::string* field_88_;   // 0x88
    ::google::protobuf::uint32 field_90_;   // 0x90
    ::google::protobuf::string* field_98_;   // 0x98
    ::google::protobuf::uint32 field_a0_;   // 0xA0
};

// 0x00000001413D4960
int Message_1413D4960::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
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
    if (has_field_60()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_60());
    }

    // optional uint32
    if (has_field_80()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_80());
    }

    // optional uint32
    if (has_field_84()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_84());
    }

    // optional uint32
    if (has_field_90()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_90());
    }

  }
  if (_has_bits_[8 / 32] & (0xffu << (8 % 32))) {
    // optional string
    if (has_field_88()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_88());
    }

    // optional string
    if (has_field_98()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_98());
    }

    // optional bool
    if (has_bit10()) {
      total_size += 1 + 1;
    }

    // optional uint32
    if (has_field_a0()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_a0());
    }

  }
  // repeated .Message_1413D4960_48
  total_size += 1 * this->field_48_size();
  for (int i = 0; i < this->field_48_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(
          this->field_48(i).Message_1413D4960_48::ByteSize());
  }

  // repeated .Message_1413DFCD0
  total_size += 1 * this->field_68_size();
  for (int i = 0; i < this->field_68_size(); i++) {
    total_size += MessageSize_1413DFCD0(this->field_68(i));
  }

  total_size += unknown_fields().size();

  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
