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

class Message_1413CC770 : public ::google::protobuf::MessageLite
{
public:
    inline int field1_size() const { return field1_.size(); }
    inline const ::google::protobuf::string& field1(int index) const { return *field1_.data()[index]; }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field3() const { return *field3_; }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint32 field4() const { return field4_; }
    inline bool has_field5() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint64 field5() const { return field5_; }
    inline bool has_field6() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::uint64 field6() const { return field6_; }
    inline bool has_field7() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline const ::google::protobuf::MessageLite& field7() const { return field7_ != NULL ? *field7_ : *default_instance_->field7_; }
    inline bool has_field8() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline ::google::protobuf::uint32 field8() const { return field8_; }
    inline bool has_field9() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline const ::google::protobuf::string& field9() const { return *field9_; }
    inline bool has_field10() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline ::google::protobuf::uint32 field10() const { return field10_; }
    inline bool has_field11() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline ::google::protobuf::uint32 field11() const { return field11_; }
    inline int field12_size() const { return field12_.size(); }
    inline const ::google::protobuf::MessageLite& field12(int index) const { return field12_.Get(index); }
    inline int field13_size() const { return field13_.size(); }
    inline const ::google::protobuf::MessageLite& field13(int index) const { return field13_.Get(index); }
    inline bool has_field14() const { return (_has_bits_[0] & 0x00001000u) != 0; }
    inline const ::google::protobuf::string& field14() const { return *field14_; }
    inline bool has_field15() const { return (_has_bits_[0] & 0x00002000u) != 0; }
    inline ::google::protobuf::uint32 field15() const { return field15_; }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    static Message_1413CC770* default_instance_;   // 0x0000000141E106B0
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::string > field1_;   // 0x38
    ::google::protobuf::string* field3_;   // 0x50
    ::google::protobuf::uint64 field5_;   // 0x58
    ::google::protobuf::uint64 field6_;   // 0x60
    ::google::protobuf::uint32 field4_;   // 0x68
    ::google::protobuf::uint32 field8_;   // 0x6C
    ::google::protobuf::MessageLite* field7_;   // 0x70
    ::google::protobuf::string* field9_;   // 0x78
    ::google::protobuf::uint32 field10_;   // 0x80
    ::google::protobuf::uint32 field11_;   // 0x84
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::MessageLite > field12_;   // 0x88
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::MessageLite > field13_;   // 0xA0
    ::google::protobuf::string* field14_;   // 0xB8
    ::google::protobuf::uint32 field15_;   // 0xC0
};

// 0x00000001413CC770
void Message_1413CC770::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // repeated String field1 = 1;
  for (int i = 0; i < this->field1_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteString(
      1, this->field1(i), output);
  }

  // optional StringMaybeAliased field3 = 3;
  if (has_field3()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      3, this->field3(), output);
  }

  // optional UInt32 field4 = 4;
  if (has_field4()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      4, this->field4(), output);
  }

  // optional UInt64 field5 = 5;
  if (has_field5()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      5, this->field5(), output);
  }

  // optional UInt64 field6 = 6;
  if (has_field6()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      6, this->field6(), output);
  }

  // optional Message field7 = 7;
  if (has_field7()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessage(
      7, this->field7(), output);
  }

  // optional UInt32 field8 = 8;
  if (has_field8()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      8, this->field8(), output);
  }

  // optional StringMaybeAliased field9 = 9;
  if (has_field9()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      9, this->field9(), output);
  }

  // optional UInt32 field10 = 10;
  if (has_field10()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      10, this->field10(), output);
  }

  // optional UInt32 field11 = 11;
  if (has_field11()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      11, this->field11(), output);
  }

  // repeated Message field12 = 12;
  for (int i = 0; i < this->field12_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessage(
      12, this->field12(i), output);
  }

  // repeated Message field13 = 13;
  for (int i = 0; i < this->field13_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessage(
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

  output->WriteRaw(unknown_fields().data(),
                   static_cast<int>(unknown_fields().size()));
}
