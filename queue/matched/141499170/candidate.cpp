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

class Message_141499170 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field1() const { return *field1_; }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field2() const { return *field2_; }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint32 field3() const { return field3_; }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::uint64 field4() const { return field4_; }
    inline bool has_field5() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::string& field5() const { return *field5_; }
    inline bool has_field100() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline float field100() const { return field100_; }
    inline bool has_field101() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline ::google::protobuf::uint64 field101() const { return field101_; }
    inline bool has_field102() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline ::google::protobuf::uint64 field102() const { return field102_; }
    inline bool has_field105() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline ::google::protobuf::uint32 field105() const { return field105_; }
    inline bool has_field106() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline ::google::protobuf::uint32 field106() const { return field106_; }
    inline bool has_field111() const { return (_has_bits_[0] & 0x00000400u) != 0; }
    inline const ::google::protobuf::MessageLite& field111() const { return field111_ != NULL ? *field111_ : *default_instance_->field111_; }
    inline bool has_field114() const { return (_has_bits_[0] & 0x00000800u) != 0; }
    inline const ::google::protobuf::MessageLite& field114() const { return field114_ != NULL ? *field114_ : *default_instance_->field114_; }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    static Message_141499170* default_instance_;   // 0x0000000141D22198
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field1_;   // 0x38
    ::google::protobuf::string* field2_;   // 0x40
    ::google::protobuf::string* field5_;   // 0x48
    ::google::protobuf::uint64 field4_;   // 0x50
    ::google::protobuf::uint32 field3_;   // 0x58
    float field100_;   // 0x5C
    ::google::protobuf::uint64 field101_;   // 0x60
    ::google::protobuf::uint64 field102_;   // 0x68
    ::google::protobuf::uint32 field105_;   // 0x70
    ::google::protobuf::uint32 field106_;   // 0x74
    ::google::protobuf::MessageLite* field111_;   // 0x78
    ::google::protobuf::MessageLite* field114_;   // 0x80
};

// 0x0000000141499170
void Message_141499170::SerializeWithCachedSizes(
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

  // optional UInt64 field4 = 4;
  if (has_field4()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      4, this->field4(), output);
  }

  // optional StringMaybeAliased field5 = 5;
  if (has_field5()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      5, this->field5(), output);
  }

  // optional Float field100 = 100;
  if (has_field100()) {
    ::google::protobuf::internal::WireFormatLite::WriteFloat(
      100, this->field100(), output);
  }

  // optional UInt64 field101 = 101;
  if (has_field101()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      101, this->field101(), output);
  }

  // optional UInt64 field102 = 102;
  if (has_field102()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      102, this->field102(), output);
  }

  // optional UInt32 field105 = 105;
  if (has_field105()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      105, this->field105(), output);
  }

  // optional UInt32 field106 = 106;
  if (has_field106()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      106, this->field106(), output);
  }

  // optional Message field111 = 111;
  if (has_field111()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessage(
      111, this->field111(), output);
  }

  // optional Message field114 = 114;
  if (has_field114()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessage(
      114, this->field114(), output);
  }

  output->WriteRaw(unknown_fields().data(),
                   static_cast<int>(unknown_fields().size()));
}
