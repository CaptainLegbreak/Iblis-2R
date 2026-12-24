// A protobuf 2.6 lite message's SerializeWithCachedSizes as protoc 2.6.1 writes it (drafted from the tags, the has-bits
// and the writers of the original); a lite message keeps its unknown fields as a string.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message_lite.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_ltcg.h"

class Message_141496BE0 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field1() const { return *field1_; }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field2() const { return *field2_; }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::string& field3() const { return *field3_; }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const ::google::protobuf::string& field4() const { return *field4_; }
    inline bool has_field5() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::uint64 field5() const { return field5_; }
    inline bool has_field6() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline ::google::protobuf::uint32 field6() const { return field6_; }
    inline bool has_field7() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline const ::google::protobuf::string& field7() const { return *field7_; }
    inline int field8_size() const { return field8_.size(); }
    inline const ::google::protobuf::string& field8(int index) const { return field8_.Get(index); }
    inline int field9_size() const { return field9_.size(); }
    inline const ::google::protobuf::string& field9(int index) const { return field9_.Get(index); }
    inline bool has_field10() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline const ::google::protobuf::string& field10() const { return *field10_; }
    inline int field11_size() const { return field11_.size(); }
    inline const ::google::protobuf::string& field11(int index) const { return field11_.Get(index); }
    inline int field12_size() const { return field12_.size(); }
    inline const ::google::protobuf::string& field12(int index) const { return field12_.Get(index); }
    inline int field13_size() const { return field13_.size(); }
    inline const ::google::protobuf::string& field13(int index) const { return field13_.Get(index); }
    inline bool has_field14() const { return (_has_bits_[0] & 0x00002000u) != 0; }
    inline const ::google::protobuf::string& field14() const { return *field14_; }
    inline bool has_field15() const { return (_has_bits_[0] & 0x00004000u) != 0; }
    inline ::google::protobuf::uint32 field15() const { return field15_; }
    inline bool has_field16() const { return (_has_bits_[0] & 0x00008000u) != 0; }
    inline const ::google::protobuf::string& field16() const { return *field16_; }
    inline int field17_size() const { return field17_.size(); }
    inline const ::google::protobuf::string& field17(int index) const { return field17_.Get(index); }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field1_;   // 0x38
    ::google::protobuf::string* field2_;   // 0x40
    ::google::protobuf::string* field3_;   // 0x48
    ::google::protobuf::string* field4_;   // 0x50
    ::google::protobuf::uint64 field5_;   // 0x58
    ::google::protobuf::string* field7_;   // 0x60
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::string > field8_;   // 0x68
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::string > field9_;   // 0x80
    ::google::protobuf::string* field10_;   // 0x98
    ::google::protobuf::uint32 field6_;   // 0xA0
    ::google::protobuf::uint32 field15_;   // 0xA4
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::string > field11_;   // 0xA8
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::string > field12_;   // 0xC0
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::string > field13_;   // 0xD8
    ::google::protobuf::string* field14_;   // 0xF0
    ::google::protobuf::string* field16_;   // 0xF8
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::string > field17_;   // 0x100
};

// 0x0000000141496BE0
void Message_141496BE0::SerializeWithCachedSizes(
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

  // optional StringMaybeAliased field3 = 3;
  if (has_field3()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      3, this->field3(), output);
  }

  // optional StringMaybeAliased field4 = 4;
  if (has_field4()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      4, this->field4(), output);
  }

  // optional UInt64 field5 = 5;
  if (has_field5()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      5, this->field5(), output);
  }

  // optional UInt32 field6 = 6;
  if (has_field6()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      6, this->field6(), output);
  }

  // optional StringMaybeAliased field7 = 7;
  if (has_field7()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      7, this->field7(), output);
  }

  // repeated String field8 = 8;
  for (int i = 0; i < this->field8_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteString(
      8, this->field8(i), output);
  }

  // repeated String field9 = 9;
  for (int i = 0; i < this->field9_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteString(
      9, this->field9(i), output);
  }

  // optional StringMaybeAliased field10 = 10;
  if (has_field10()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      10, this->field10(), output);
  }

  // repeated String field11 = 11;
  for (int i = 0; i < this->field11_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteString(
      11, this->field11(i), output);
  }

  // repeated String field12 = 12;
  for (int i = 0; i < this->field12_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteString(
      12, this->field12(i), output);
  }

  // repeated String field13 = 13;
  for (int i = 0; i < this->field13_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteString(
      13, this->field13(i), output);
  }

  // optional StringMaybeAliased field14 = 14;
  if (has_field14()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      14, this->field14(), output);
  }

  // optional UInt32 field15 = 15;
  if (has_field15()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      15, this->field15(), output);
  }

  // optional StringMaybeAliased field16 = 16;
  if (has_field16()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      16, this->field16(), output);
  }

  // repeated String field17 = 17;
  for (int i = 0; i < this->field17_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteString(
      17, this->field17(i), output);
  }

  output->WriteRaw(unknown_fields().data(),
                   static_cast<int>(unknown_fields().size()));
}
