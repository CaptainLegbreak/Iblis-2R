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

class Message_14133B330 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field1() const { return *field1_; }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::MessageLite& field2() const { return field2_ != NULL ? *field2_ : *default_instance_->field2_; }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint32 field3() const { return field3_; }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const ::google::protobuf::string& field4() const { return *field4_; }
    inline bool has_field5() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const ::google::protobuf::string& field5() const { return *field5_; }
    inline bool has_field6() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline ::google::protobuf::uint32 field6() const { return field6_; }
    inline bool has_field7() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline ::google::protobuf::uint32 field7() const { return field7_; }
    inline bool has_field8() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline bool field8() const { return field8_; }
    inline int field9_size() const { return field9_.size(); }
    inline const ::google::protobuf::string& field9(int index) const { return field9_.Get(index); }
    inline bool has_field10() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline const ::google::protobuf::string& field10() const { return *field10_; }
    inline bool has_field11() const { return (_has_bits_[0] & 0x00000400u) != 0; }
    inline const ::google::protobuf::string& field11() const { return *field11_; }
    inline bool has_field12() const { return (_has_bits_[0] & 0x00000800u) != 0; }
    inline const ::google::protobuf::string& field12() const { return *field12_; }
    inline bool has_field13() const { return (_has_bits_[0] & 0x00001000u) != 0; }
    inline const ::google::protobuf::string& field13() const { return *field13_; }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    static Message_14133B330* default_instance_;   // 0x0000000141D214B0
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field1_;   // 0x38
    ::google::protobuf::MessageLite* field2_;   // 0x40
    ::google::protobuf::string* field4_;   // 0x48
    ::google::protobuf::uint32 field3_;   // 0x50
    ::google::protobuf::uint32 field6_;   // 0x54
    ::google::protobuf::string* field5_;   // 0x58
    ::google::protobuf::uint32 field7_;   // 0x60
    bool field8_;   // 0x64
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::string > field9_;   // 0x68
    ::google::protobuf::string* field10_;   // 0x80
    ::google::protobuf::string* field11_;   // 0x88
    ::google::protobuf::string* field12_;   // 0x90
    ::google::protobuf::string* field13_;   // 0x98
};

// 0x000000014133B330
void Message_14133B330::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional BytesMaybeAliased field1 = 1;
  if (has_field1()) {
    ::google::protobuf::internal::WireFormatLite::WriteBytesMaybeAliased(
      1, this->field1(), output);
  }

  // optional Message field2 = 2;
  if (has_field2()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessage(
      2, this->field2(), output);
  }

  // optional UInt32 field3 = 3;
  if (has_field3()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      3, this->field3(), output);
  }

  // optional StringMaybeAliased field4 = 4;
  if (has_field4()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      4, this->field4(), output);
  }

  // optional StringMaybeAliased field5 = 5;
  if (has_field5()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      5, this->field5(), output);
  }

  // optional UInt32 field6 = 6;
  if (has_field6()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      6, this->field6(), output);
  }

  // optional UInt32 field7 = 7;
  if (has_field7()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      7, this->field7(), output);
  }

  // optional Bool field8 = 8;
  if (has_field8()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      8, this->field8(), output);
  }

  // repeated Bytes field9 = 9;
  for (int i = 0; i < this->field9_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteBytes(
      9, this->field9(i), output);
  }

  // optional BytesMaybeAliased field10 = 10;
  if (has_field10()) {
    ::google::protobuf::internal::WireFormatLite::WriteBytesMaybeAliased(
      10, this->field10(), output);
  }

  // optional StringMaybeAliased field11 = 11;
  if (has_field11()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      11, this->field11(), output);
  }

  // optional StringMaybeAliased field12 = 12;
  if (has_field12()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      12, this->field12(), output);
  }

  // optional StringMaybeAliased field13 = 13;
  if (has_field13()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      13, this->field13(), output);
  }

  output->WriteRaw(unknown_fields().data(),
                   static_cast<int>(unknown_fields().size()));
}
