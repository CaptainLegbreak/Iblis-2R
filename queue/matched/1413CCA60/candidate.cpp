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

class Message_1413CCA60_70 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint32 field_38() const { return field_38_; }
    inline bool has_field_3c() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint32 field_3c() const { return field_3c_; }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint64 field_40() const { return field_40_; }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint32 field_38_;   // 0x38
    ::google::protobuf::uint32 field_3c_;   // 0x3C
    ::google::protobuf::uint64 field_40_;   // 0x40
};

// sized inline: LTCG inlined this message's ByteSize
__forceinline int Message_1413CCA60_70::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint32
    if (has_field_38()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_38());
    }

    // optional uint32
    if (has_field_3c()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_3c());
    }

    // optional uint64
    if (has_field_40()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field_40());
    }

  }
  total_size += unknown_fields().size();

  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}

class Message_1413CCA60_88 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::int32 field_40() const { return field_40_; }
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field_38() const { return *field_38_; }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_38_;   // 0x38
    ::google::protobuf::int32 field_40_;   // 0x40
};

// sized inline: LTCG inlined this message's ByteSize
__forceinline int Message_1413CCA60_88::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional int32
    if (has_field_40()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field_40());
    }

    // optional string
    if (has_field_38()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_38());
    }

  }
  total_size += unknown_fields().size();

  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}

class Message_1413CCA60_a0 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field_38() const { return *field_38_; }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint64 field_40() const { return field_40_; }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_38_;   // 0x38
    ::google::protobuf::uint64 field_40_;   // 0x40
};

// sized inline: LTCG inlined this message's ByteSize
__forceinline int Message_1413CCA60_a0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional string
    if (has_field_38()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_38());
    }

    // optional uint64
    if (has_field_40()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field_40());
    }

  }
  total_size += unknown_fields().size();

  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}

class Message_1413CCA60 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field_50() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field_50() const { return *field_50_; }
    inline bool has_field_68() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint32 field_68() const { return field_68_; }
    inline bool has_field_58() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint64 field_58() const { return field_58_; }
    inline bool has_field_60() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::uint64 field_60() const { return field_60_; }
    inline bool has_field_70() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline const Message_1413CCA60_70& field_70() const {
      return field_70_ != NULL ? *field_70_ : *default_instance_->field_70_;
    }
    inline bool has_field_6c() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline ::google::protobuf::uint32 field_6c() const { return field_6c_; }
    inline bool has_field_78() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline const ::google::protobuf::string& field_78() const { return *field_78_; }
    inline bool has_field_80() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline ::google::protobuf::uint32 field_80() const { return field_80_; }
    inline bool has_field_84() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline ::google::protobuf::uint32 field_84() const { return field_84_; }
    inline bool has_field_b8() const { return (_has_bits_[0] & 0x00001000u) != 0; }
    inline const ::google::protobuf::string& field_b8() const { return *field_b8_; }
    inline bool has_field_c0() const { return (_has_bits_[0] & 0x00002000u) != 0; }
    inline ::google::protobuf::uint32 field_c0() const { return field_c0_; }
    inline int field_38_size() const { return field_38_.size(); }
    inline const ::google::protobuf::string& field_38(int index) const { return field_38_.Get(index); }
    inline int field_88_size() const { return field_88_.size(); }
    inline const Message_1413CCA60_88& field_88(int index) const { return field_88_.Get(index); }
    inline int field_a0_size() const { return field_a0_.size(); }
    inline const Message_1413CCA60_a0& field_a0(int index) const { return field_a0_.Get(index); }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    static Message_1413CCA60* default_instance_;   // 0x0000000141E106B0
    int ByteSize() const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::string > field_38_;   // 0x38
    ::google::protobuf::string* field_50_;   // 0x50
    ::google::protobuf::uint64 field_58_;   // 0x58
    ::google::protobuf::uint64 field_60_;   // 0x60
    ::google::protobuf::uint32 field_68_;   // 0x68
    ::google::protobuf::uint32 field_6c_;   // 0x6C
    Message_1413CCA60_70* field_70_;   // 0x70
    ::google::protobuf::string* field_78_;   // 0x78
    ::google::protobuf::uint32 field_80_;   // 0x80
    ::google::protobuf::uint32 field_84_;   // 0x84
    ::google::protobuf::RepeatedPtrField< Message_1413CCA60_88 > field_88_;   // 0x88
    ::google::protobuf::RepeatedPtrField< Message_1413CCA60_a0 > field_a0_;   // 0xA0
    ::google::protobuf::string* field_b8_;   // 0xB8
    ::google::protobuf::uint32 field_c0_;   // 0xC0
};

// 0x00000001413CCA60
int Message_1413CCA60::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[1 / 32] & (0xffu << (1 % 32))) {
    // optional string
    if (has_field_50()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_50());
    }

    // optional uint32
    if (has_field_68()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_68());
    }

    // optional uint64
    if (has_field_58()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field_58());
    }

    // optional uint64
    if (has_field_60()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field_60());
    }

    // optional .Message_1413CCA60_70
    if (has_field_70()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(
          this->field_70().Message_1413CCA60_70::ByteSize());
    }

    // optional uint32
    if (has_field_6c()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_6c());
    }

    // optional string
    if (has_field_78()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_78());
    }

  }
  if (_has_bits_[8 / 32] & (0xffu << (8 % 32))) {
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

    // optional string
    if (has_field_b8()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_b8());
    }

    // optional uint32
    if (has_field_c0()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_c0());
    }

  }
  // repeated string
  total_size += 1 * this->field_38_size();
  for (int i = 0; i < this->field_38_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::StringSize(
      this->field_38(i));
  }

  // repeated .Message_1413CCA60_88
  total_size += 1 * this->field_88_size();
  for (int i = 0; i < this->field_88_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(
          this->field_88(i).Message_1413CCA60_88::ByteSize());
  }

  // repeated .Message_1413CCA60_a0
  total_size += 1 * this->field_a0_size();
  for (int i = 0; i < this->field_a0_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(
          this->field_a0(i).Message_1413CCA60_a0::ByteSize());
  }

  total_size += unknown_fields().size();

  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
