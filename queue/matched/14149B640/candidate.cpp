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

class Message_14149B640 : public ::google::protobuf::MessageLite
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
    inline bool has_field103() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline float field103() const { return field103_; }
    inline bool has_field104() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline float field104() const { return field104_; }
    inline bool has_field105() const { return (_has_bits_[0] & 0x00000400u) != 0; }
    inline ::google::protobuf::uint32 field105() const { return field105_; }
    inline bool has_field106() const { return (_has_bits_[0] & 0x00000800u) != 0; }
    inline ::google::protobuf::uint32 field106() const { return field106_; }
    inline bool has_field107() const { return (_has_bits_[0] & 0x00001000u) != 0; }
    inline ::google::protobuf::uint32 field107() const { return field107_; }
    inline bool has_field108() const { return (_has_bits_[0] & 0x00002000u) != 0; }
    inline ::google::protobuf::uint32 field108() const { return field108_; }
    inline bool has_field109() const { return (_has_bits_[0] & 0x00004000u) != 0; }
    inline ::google::protobuf::uint32 field109() const { return field109_; }
    inline bool has_field110() const { return (_has_bits_[0] & 0x00008000u) != 0; }
    inline float field110() const { return field110_; }
    inline bool has_field111() const { return (_has_bits_[0] & 0x00010000u) != 0; }
    inline const ::google::protobuf::MessageLite& field111() const { return field111_ != NULL ? *field111_ : *default_instance_->field111_; }
    inline bool has_field112() const { return (_has_bits_[0] & 0x00020000u) != 0; }
    inline float field112() const { return field112_; }
    inline bool has_field113() const { return (_has_bits_[0] & 0x00040000u) != 0; }
    inline float field113() const { return field113_; }
    inline bool has_field114() const { return (_has_bits_[0] & 0x00080000u) != 0; }
    inline const ::google::protobuf::MessageLite& field114() const { return field114_ != NULL ? *field114_ : *default_instance_->field114_; }
    inline bool has_field115() const { return (_has_bits_[0] & 0x00100000u) != 0; }
    inline const ::google::protobuf::MessageLite& field115() const { return field115_ != NULL ? *field115_ : *default_instance_->field115_; }
    inline bool has_field200() const { return (_has_bits_[0] & 0x00200000u) != 0; }
    inline const ::google::protobuf::MessageLite& field200() const { return field200_ != NULL ? *field200_ : *default_instance_->field200_; }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    static Message_14149B640* default_instance_;   // 0x0000000141D221B0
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
    float field103_;   // 0x70
    float field104_;   // 0x74
    ::google::protobuf::uint32 field105_;   // 0x78
    ::google::protobuf::uint32 field106_;   // 0x7C
    ::google::protobuf::uint32 field107_;   // 0x80
    ::google::protobuf::uint32 field108_;   // 0x84
    ::google::protobuf::uint32 field109_;   // 0x88
    float field110_;   // 0x8C
    ::google::protobuf::MessageLite* field111_;   // 0x90
    float field112_;   // 0x98
    float field113_;   // 0x9C
    ::google::protobuf::MessageLite* field114_;   // 0xA0
    ::google::protobuf::MessageLite* field115_;   // 0xA8
    ::google::protobuf::MessageLite* field200_;   // 0xB0
};

// 0x000000014149B640
void Message_14149B640::SerializeWithCachedSizes(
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

  // optional Float field103 = 103;
  if (has_field103()) {
    ::google::protobuf::internal::WireFormatLite::WriteFloat(
      103, this->field103(), output);
  }

  // optional Float field104 = 104;
  if (has_field104()) {
    ::google::protobuf::internal::WireFormatLite::WriteFloat(
      104, this->field104(), output);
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

  // optional UInt32 field107 = 107;
  if (has_field107()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      107, this->field107(), output);
  }

  // optional UInt32 field108 = 108;
  if (has_field108()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      108, this->field108(), output);
  }

  // optional UInt32 field109 = 109;
  if (has_field109()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      109, this->field109(), output);
  }

  // optional Float field110 = 110;
  if (has_field110()) {
    ::google::protobuf::internal::WireFormatLite::WriteFloat(
      110, this->field110(), output);
  }

  // optional Message field111 = 111;
  if (has_field111()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessage(
      111, this->field111(), output);
  }

  // optional Float field112 = 112;
  if (has_field112()) {
    ::google::protobuf::internal::WireFormatLite::WriteFloat(
      112, this->field112(), output);
  }

  // optional Float field113 = 113;
  if (has_field113()) {
    ::google::protobuf::internal::WireFormatLite::WriteFloat(
      113, this->field113(), output);
  }

  // optional Message field114 = 114;
  if (has_field114()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessage(
      114, this->field114(), output);
  }

  // optional Message field115 = 115;
  if (has_field115()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessage(
      115, this->field115(), output);
  }

  // optional Message field200 = 200;
  if (has_field200()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessage(
      200, this->field200(), output);
  }

  output->WriteRaw(unknown_fields().data(),
                   static_cast<int>(unknown_fields().size()));
}
