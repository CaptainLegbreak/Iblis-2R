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

class Message_141345F40 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field2() const { return *field2_; }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field3() const { return *field3_; }
    inline int field4_size() const { return field4_.size(); }
    inline const ::google::protobuf::MessageLite& field4(int index) const { return field4_.Get(index); }
    inline bool has_field6() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const ::google::protobuf::string& field6() const { return *field6_; }
    inline int field7_size() const { return field7_.size(); }
    inline const ::google::protobuf::MessageLite& field7(int index) const { return field7_.Get(index); }
    inline bool has_field9() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline ::google::protobuf::uint32 field9() const { return field9_; }
    inline bool has_field10() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline ::google::protobuf::uint32 field10() const { return field10_; }
    inline bool has_field11() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline ::google::protobuf::uint32 field11() const { return field11_; }
    inline bool has_field12() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline const ::google::protobuf::string& field12() const { return *field12_; }
    inline bool has_field13() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline const ::google::protobuf::string& field13() const { return *field13_; }
    inline bool has_field14() const { return (_has_bits_[0] & 0x00000400u) != 0; }
    inline bool field14() const { return field14_; }
    inline bool has_field15() const { return (_has_bits_[0] & 0x00000800u) != 0; }
    inline ::google::protobuf::uint32 field15() const { return field15_; }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field2_;   // 0x38
    ::google::protobuf::string* field3_;   // 0x40
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::MessageLite > field4_;   // 0x48
    ::google::protobuf::string* field6_;   // 0x60
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::MessageLite > field7_;   // 0x68
    ::google::protobuf::uint32 field9_;   // 0x80
    ::google::protobuf::uint32 field10_;   // 0x84
    ::google::protobuf::string* field12_;   // 0x88
    ::google::protobuf::uint32 field11_;   // 0x90
    bool field14_;   // 0x94
    ::google::protobuf::string* field13_;   // 0x98
    ::google::protobuf::uint32 field15_;   // 0xA0
};

// 0x0000000141345F40
void Message_141345F40::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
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

  // repeated Message field4 = 4;
  for (int i = 0; i < this->field4_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessage(
      4, this->field4(i), output);
  }

  // optional StringMaybeAliased field6 = 6;
  if (has_field6()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      6, this->field6(), output);
  }

  // repeated Message field7 = 7;
  for (int i = 0; i < this->field7_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessage(
      7, this->field7(i), output);
  }

  // optional UInt32 field9 = 9;
  if (has_field9()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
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

  // optional Bool field14 = 14;
  if (has_field14()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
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
