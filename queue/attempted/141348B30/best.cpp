// A protobuf 2.6 lite message's SerializeWithCachedSizes as protoc 2.6.1 writes it (drafted from the tags, the has-bits
// and the writers of the original); a lite message keeps its unknown fields as a string.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message_lite.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_ltcg.h"

class Message_141348B30 : public ::google::protobuf::MessageLite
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
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field1_;   // 0x38
    ::google::protobuf::string* field3_;   // 0x40
    ::google::protobuf::uint32 field2_;   // 0x48
    ::google::protobuf::uint32 field4_;   // 0x4C
    ::google::protobuf::string* field5_;   // 0x50
    ::google::protobuf::uint32 field7_;   // 0x58
    ::google::protobuf::uint32 field8_;   // 0x5C
    bool field6_;   // 0x60
    bool field11_;   // 0x61
    ::google::protobuf::uint32 field9_;   // 0x64
    ::google::protobuf::string* field10_;   // 0x68
    ::google::protobuf::uint64 field13_;   // 0x70
    ::google::protobuf::uint64 field14_;   // 0x78
    ::google::protobuf::uint32 field12_;   // 0x80
};

// 0x0000000141348B30
void Message_141348B30::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional StringMaybeAliased field1 = 1;
  if (has_field1()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      1, this->field1(), output);
  }

  // optional UInt32 field2 = 2;
  if (has_field2()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      2, this->field2(), output);
  }

  // optional BytesMaybeAliased field3 = 3;
  if (has_field3()) {
    ::google::protobuf::internal::WireFormatLite::WriteBytesMaybeAliased(
      3, this->field3(), output);
  }

  // optional UInt32 field4 = 4;
  if (has_field4()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      4, this->field4(), output);
  }

  // optional StringMaybeAliased field5 = 5;
  if (has_field5()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      5, this->field5(), output);
  }

  // optional Bool field6 = 6;
  if (has_field6()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      6, this->field6(), output);
  }

  // optional UInt32 field7 = 7;
  if (has_field7()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      7, this->field7(), output);
  }

  // optional UInt32 field8 = 8;
  if (has_field8()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      8, this->field8(), output);
  }

  // optional UInt32 field9 = 9;
  if (has_field9()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      9, this->field9(), output);
  }

  // optional StringMaybeAliased field10 = 10;
  if (has_field10()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      10, this->field10(), output);
  }

  // optional Bool field11 = 11;
  if (has_field11()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      11, this->field11(), output);
  }

  // optional UInt32 field12 = 12;
  if (has_field12()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      12, this->field12(), output);
  }

  // optional UInt64 field13 = 13;
  if (has_field13()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      13, this->field13(), output);
  }

  // optional UInt64 field14 = 14;
  if (has_field14()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      14, this->field14(), output);
  }

  output->WriteRaw(unknown_fields().data(),
                   static_cast<int>(unknown_fields().size()));
}
