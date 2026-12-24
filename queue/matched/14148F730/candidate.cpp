// A protobuf 2.6 lite message's SerializeWithCachedSizes as protoc 2.6.1 writes it (drafted from the tags, the has-bits
// and the writers of the original); a lite message keeps its unknown fields as a string.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message_lite.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_ltcg.h"

class Message_14148F730 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field1() const { return *field1_; }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field2() const { return *field2_; }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::uint32 field3() const { return field3_; }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline ::google::protobuf::int32 field4() const { return field4_; }
    inline bool has_field5() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline ::google::protobuf::uint64 field5() const { return field5_; }
    inline bool has_field6() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::string& field6() const { return *field6_; }
    inline bool has_field7() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline const ::google::protobuf::string& field7() const { return *field7_; }
    inline bool has_field8() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline ::google::protobuf::uint64 field8() const { return field8_; }
    inline bool has_field9() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline ::google::protobuf::uint64 field9() const { return field9_; }
    inline bool has_field102() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const ::google::protobuf::string& field102() const { return *field102_; }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field1_;   // 0x38
    ::google::protobuf::string* field2_;   // 0x40
    ::google::protobuf::string* field6_;   // 0x48
    ::google::protobuf::string* field102_;   // 0x50
    ::google::protobuf::uint32 field3_;   // 0x58
    ::google::protobuf::int32 field4_;   // 0x5C
    ::google::protobuf::uint64 field5_;   // 0x60
    ::google::protobuf::string* field7_;   // 0x68
    ::google::protobuf::uint64 field8_;   // 0x70
    ::google::protobuf::uint64 field9_;   // 0x78
};

// 0x000000014148F730
void Message_14148F730::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional StringMaybeAliased field1 = 1;
  if (has_field1()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      1, this->field1(), output);
  }

  // optional StringMaybeAliased field2 = 2;
  if (has_field2()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      2, this->field2(), output);
  }

  // optional UInt32 field3 = 3;
  if (has_field3()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      3, this->field3(), output);
  }

  // optional Int32 field4 = 4;
  if (has_field4()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(
      4, this->field4(), output);
  }

  // optional UInt64 field5 = 5;
  if (has_field5()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      5, this->field5(), output);
  }

  // optional StringMaybeAliased field6 = 6;
  if (has_field6()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      6, this->field6(), output);
  }

  // optional StringMaybeAliased field7 = 7;
  if (has_field7()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      7, this->field7(), output);
  }

  // optional UInt64 field8 = 8;
  if (has_field8()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      8, this->field8(), output);
  }

  // optional UInt64 field9 = 9;
  if (has_field9()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      9, this->field9(), output);
  }

  // optional StringMaybeAliased field102 = 102;
  if (has_field102()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      102, this->field102(), output);
  }

  output->WriteRaw(unknown_fields().data(),
                   static_cast<int>(unknown_fields().size()));
}
