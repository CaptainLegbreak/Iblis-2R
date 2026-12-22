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

class Message_141525510 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field_38() const { return *field_38_; }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field_40() const { return *field_40_; }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::string& field_48() const { return *field_48_; }
    inline bool has_field_50() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const ::google::protobuf::string& field_50() const { return *field_50_; }
    inline bool has_field_58() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::uint64 field_58() const { return field_58_; }
    inline bool has_field_a0() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline ::google::protobuf::uint32 field_a0() const { return field_a0_; }
    inline bool has_field_60() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline const ::google::protobuf::string& field_60() const { return *field_60_; }
    inline bool has_field_98() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline const ::google::protobuf::string& field_98() const { return *field_98_; }
    inline bool has_field_f0() const { return (_has_bits_[0] & 0x00002000u) != 0; }
    inline const ::google::protobuf::string& field_f0() const { return *field_f0_; }
    inline bool has_field_a4() const { return (_has_bits_[0] & 0x00004000u) != 0; }
    inline ::google::protobuf::uint32 field_a4() const { return field_a4_; }
    inline bool has_field_f8() const { return (_has_bits_[0] & 0x00008000u) != 0; }
    inline const ::google::protobuf::string& field_f8() const { return *field_f8_; }
    inline int field_68_size() const { return field_68_.size(); }
    inline const ::google::protobuf::string& field_68(int index) const { return field_68_.Get(index); }
    inline int field_80_size() const { return field_80_.size(); }
    inline const ::google::protobuf::string& field_80(int index) const { return field_80_.Get(index); }
    inline int field_a8_size() const { return field_a8_.size(); }
    inline const ::google::protobuf::string& field_a8(int index) const { return field_a8_.Get(index); }
    inline int field_c0_size() const { return field_c0_.size(); }
    inline const ::google::protobuf::string& field_c0(int index) const { return field_c0_.Get(index); }
    inline int field_d8_size() const { return field_d8_.size(); }
    inline const ::google::protobuf::string& field_d8(int index) const { return field_d8_.Get(index); }
    inline int field_100_size() const { return field_100_.size(); }
    inline const ::google::protobuf::string& field_100(int index) const { return field_100_.Get(index); }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    int ByteSize() const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_38_;   // 0x38
    ::google::protobuf::string* field_40_;   // 0x40
    ::google::protobuf::string* field_48_;   // 0x48
    ::google::protobuf::string* field_50_;   // 0x50
    ::google::protobuf::uint64 field_58_;   // 0x58
    ::google::protobuf::string* field_60_;   // 0x60
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::string > field_68_;   // 0x68
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::string > field_80_;   // 0x80
    ::google::protobuf::string* field_98_;   // 0x98
    ::google::protobuf::uint32 field_a0_;   // 0xA0
    ::google::protobuf::uint32 field_a4_;   // 0xA4
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::string > field_a8_;   // 0xA8
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::string > field_c0_;   // 0xC0
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::string > field_d8_;   // 0xD8
    ::google::protobuf::string* field_f0_;   // 0xF0
    ::google::protobuf::string* field_f8_;   // 0xF8
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::string > field_100_;   // 0x100
};

// 0x0000000141525510
int Message_141525510::ByteSize() const {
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
    if (has_field_48()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_48());
    }

    // optional string
    if (has_field_50()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_50());
    }

    // optional uint64
    if (has_field_58()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field_58());
    }

    // optional uint32
    if (has_field_a0()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_a0());
    }

    // optional string
    if (has_field_60()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_60());
    }

  }
  if (_has_bits_[9 / 32] & (0xffu << (9 % 32))) {
    // optional string
    if (has_field_98()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_98());
    }

    // optional string
    if (has_field_f0()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_f0());
    }

    // optional uint32
    if (has_field_a4()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_a4());
    }

    // optional string
    if (has_field_f8()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_f8());
    }

  }
  // repeated string
  total_size += 1 * this->field_68_size();
  for (int i = 0; i < this->field_68_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::StringSize(
      this->field_68(i));
  }

  // repeated string
  total_size += 1 * this->field_80_size();
  for (int i = 0; i < this->field_80_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::StringSize(
      this->field_80(i));
  }

  // repeated string
  total_size += 1 * this->field_a8_size();
  for (int i = 0; i < this->field_a8_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::StringSize(
      this->field_a8(i));
  }

  // repeated string
  total_size += 1 * this->field_c0_size();
  for (int i = 0; i < this->field_c0_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::StringSize(
      this->field_c0(i));
  }

  // repeated string
  total_size += 1 * this->field_d8_size();
  for (int i = 0; i < this->field_d8_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::StringSize(
      this->field_d8(i));
  }

  // repeated string
  total_size += 2 * this->field_100_size();
  for (int i = 0; i < this->field_100_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::StringSize(
      this->field_100(i));
  }

  total_size += unknown_fields().size();

  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
