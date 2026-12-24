// A protobuf 2.6 lite message's SerializeWithCachedSizes as protoc 2.6.1 writes it (drafted from the tags, the has-bits
// and the writers of the original); a lite message keeps its unknown fields as a string.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message_lite.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

// wire_format_lite.cc's, inlined by link-time code generation
__forceinline void WireFormatLite::WriteMessage(int field_number,
                                                const MessageLite& value,
                                                io::CodedOutputStream* output) {
  WriteTag(field_number, WIRETYPE_LENGTH_DELIMITED, output);
  const int size = value.GetCachedSize();
  output->WriteVarint32(size);
  value.SerializeWithCachedSizes(output);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141489290 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::MessageLite& field1() const { return field1_ != NULL ? *field1_ : *default_instance_->field1_; }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint64 field2() const { return field2_; }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint64 field3() const { return field3_; }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const ::google::protobuf::MessageLite& field4() const { return field4_ != NULL ? *field4_ : *default_instance_->field4_; }
    inline bool has_field5() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const ::google::protobuf::MessageLite& field5() const { return field5_ != NULL ? *field5_ : *default_instance_->field5_; }
    inline bool has_field6() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline const ::google::protobuf::string& field6() const { return *field6_; }
    inline bool has_field7() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline ::google::protobuf::uint32 field7() const { return field7_; }
    inline bool has_field8() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline ::google::protobuf::uint64 field8() const { return field8_; }
    inline bool has_field9() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline ::google::protobuf::uint64 field9() const { return field9_; }
    inline bool has_field10() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline const ::google::protobuf::string& field10() const { return *field10_; }
    inline bool has_field20() const { return (_has_bits_[0] & 0x00000400u) != 0; }
    inline const ::google::protobuf::MessageLite& field20() const { return field20_ != NULL ? *field20_ : *default_instance_->field20_; }
    inline bool has_field21() const { return (_has_bits_[0] & 0x00000800u) != 0; }
    inline const ::google::protobuf::MessageLite& field21() const { return field21_ != NULL ? *field21_ : *default_instance_->field21_; }
    inline bool has_field1000() const { return (_has_bits_[0] & 0x00001000u) != 0; }
    inline const ::google::protobuf::MessageLite& field1000() const { return field1000_ != NULL ? *field1000_ : *default_instance_->field1000_; }
    inline bool has_field1001() const { return (_has_bits_[0] & 0x00002000u) != 0; }
    inline const ::google::protobuf::MessageLite& field1001() const { return field1001_ != NULL ? *field1001_ : *default_instance_->field1001_; }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    static Message_141489290* default_instance_;   // 0x0000000141D22130
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::MessageLite* field1_;   // 0x38
    ::google::protobuf::uint64 field2_;   // 0x40
    ::google::protobuf::uint64 field3_;   // 0x48
    ::google::protobuf::MessageLite* field4_;   // 0x50
    ::google::protobuf::MessageLite* field5_;   // 0x58
    ::google::protobuf::string* field6_;   // 0x60
    ::google::protobuf::uint64 field8_;   // 0x68
    ::google::protobuf::uint64 field9_;   // 0x70
    ::google::protobuf::string* field10_;   // 0x78
    ::google::protobuf::MessageLite* field20_;   // 0x80
    ::google::protobuf::MessageLite* field21_;   // 0x88
    ::google::protobuf::MessageLite* field1000_;   // 0x90
    ::google::protobuf::MessageLite* field1001_;   // 0x98
    ::google::protobuf::uint32 field7_;   // 0xA0
};

// 0x0000000141489290
void Message_141489290::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional Message field1 = 1;
  if (has_field1()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessage(
      1, this->field1(), output);
  }

  // optional UInt64 field2 = 2;
  if (has_field2()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      2, this->field2(), output);
  }

  // optional UInt64 field3 = 3;
  if (has_field3()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      3, this->field3(), output);
  }

  // optional Message field4 = 4;
  if (has_field4()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessage(
      4, this->field4(), output);
  }

  // optional Message field5 = 5;
  if (has_field5()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessage(
      5, this->field5(), output);
  }

  // optional StringMaybeAliased field6 = 6;
  if (has_field6()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      6, this->field6(), output);
  }

  // optional UInt32 field7 = 7;
  if (has_field7()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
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

  // optional StringMaybeAliased field10 = 10;
  if (has_field10()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      10, this->field10(), output);
  }

  // optional Message field20 = 20;
  if (has_field20()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessage(
      20, this->field20(), output);
  }

  // optional Message field21 = 21;
  if (has_field21()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessage(
      21, this->field21(), output);
  }

  // optional Message field1000 = 1000;
  if (has_field1000()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessage(
      1000, this->field1000(), output);
  }

  // optional Message field1001 = 1001;
  if (has_field1001()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessage(
      1001, this->field1001(), output);
  }

  output->WriteRaw(unknown_fields().data(),
                   static_cast<int>(unknown_fields().size()));
}
