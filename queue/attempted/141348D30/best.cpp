// A protobuf 2.6.1 lite message's ByteSize, as protoc writes it (unknown fields kept as a string): two optional
// uint64 fields. VarintSize64 stays out of line (wire_format_ltcg.h), and LTCG knew it
// leaves r8/r9 alone, so the message and the has-bits stay there across the call.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message_lite.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format_ltcg.h"

class Object_141348D30 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field1() const { return *field1_; }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint32 field2() const { return field2_; }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::string& field3() const { return *field3_; }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint32 field4() const { return field4_; }
    inline bool has_field5() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const ::google::protobuf::string& field5() const { return *field5_; }
    inline bool has_field6() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline bool field6() const { return field6_; }
    inline bool has_field7() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline ::google::protobuf::uint32 field7() const { return field7_; }
    inline bool has_field8() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline ::google::protobuf::uint32 field8() const { return field8_; }
    inline bool has_field9() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline ::google::protobuf::uint32 field9() const { return field9_; }
    inline bool has_field10() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline const ::google::protobuf::string& field10() const { return *field10_; }
    inline bool has_field11() const { return (_has_bits_[0] & 0x00000400u) != 0; }
    inline bool field11() const { return field11_; }
    inline bool has_field12() const { return (_has_bits_[0] & 0x00000800u) != 0; }
    inline ::google::protobuf::uint32 field12() const { return field12_; }
    inline bool has_field13() const { return (_has_bits_[0] & 0x00001000u) != 0; }
    inline ::google::protobuf::uint64 field13() const { return field13_; }
    inline bool has_field14() const { return (_has_bits_[0] & 0x00002000u) != 0; }
    inline ::google::protobuf::uint64 field14() const { return field14_; }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    int ByteSize() const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field1_;   // 0x38
    ::google::protobuf::string* field3_;   // 0x40
    ::google::protobuf::uint32 field2_;   // 0x48
    ::google::protobuf::uint32 field4_;   // 0x4c
    ::google::protobuf::string* field5_;   // 0x50
    ::google::protobuf::uint32 field7_;   // 0x58
    ::google::protobuf::uint32 field8_;   // 0x5c
    bool field6_;   // 0x60
    ::google::protobuf::uint32 field9_;   // 0x64
    ::google::protobuf::string* field10_;   // 0x68
    ::google::protobuf::uint64 field13_;   // 0x70
    ::google::protobuf::uint64 field14_;   // 0x78
    ::google::protobuf::uint32 field12_;   // 0x80
    bool field11_;   // 0x84
};

// 0x0000000141348D30
int Object_141348D30::ByteSize() const
{
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional bytes field1 = 1;
    if (has_field1()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::BytesSize(
          this->field1());
    }

    // optional uint32 field2 = 2;
    if (has_field2()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field2());
    }

    // optional bytes field3 = 3;
    if (has_field3()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::BytesSize(
          this->field3());
    }

    // optional uint32 field4 = 4;
    if (has_field4()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field4());
    }

    // optional bytes field5 = 5;
    if (has_field5()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::BytesSize(
          this->field5());
    }

    // optional bool field6 = 6;
    if (has_field6()) {
      total_size += 1 + 1;
    }

    // optional uint32 field7 = 7;
    if (has_field7()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field7());
    }

    // optional uint32 field8 = 8;
    if (has_field8()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field8());
    }

  }
  if (_has_bits_[8 / 32] & (0xffu << (8 % 32))) {
    // optional uint32 field9 = 9;
    if (has_field9()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field9());
    }

    // optional bytes field10 = 10;
    if (has_field10()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::BytesSize(
          this->field10());
    }

    // optional bool field11 = 11;
    if (has_field11()) {
      total_size += 1 + 1;
    }

    // optional uint32 field12 = 12;
    if (has_field12()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field12());
    }

    // optional uint64 field13 = 13;
    if (has_field13()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field13());
    }

    // optional uint64 field14 = 14;
    if (has_field14()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field14());
    }

  }
  total_size += unknown_fields().size();

  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
