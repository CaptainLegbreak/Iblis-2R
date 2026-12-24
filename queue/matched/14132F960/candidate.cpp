// A protobuf 2.6 lite message's SerializeWithCachedSizes as protoc 2.6.1 writes it (drafted from the tags, the has-bits
// and the writers of the original); a lite message keeps its unknown fields as a string.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message_lite.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_ltcg.h"

class Message_14132F960 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint32 field1() const { return field1_; }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint32 field2() const { return field2_; }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint32 field3() const { return field3_; }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint32 field4() const { return field4_; }
    inline bool has_field5() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::uint32 field5() const { return field5_; }
    inline bool has_field6() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline ::google::protobuf::uint64 field6() const { return field6_; }
    inline bool has_field9() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline bool field9() const { return field9_; }
    inline bool has_field12() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline const ::google::protobuf::string& field12() const { return *field12_; }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint32 field1_;   // 0x38
    ::google::protobuf::uint32 field2_;   // 0x3C
    ::google::protobuf::uint32 field3_;   // 0x40
    ::google::protobuf::uint32 field4_;   // 0x44
    ::google::protobuf::uint64 field6_;   // 0x48
    ::google::protobuf::uint32 field5_;   // 0x50
    bool field9_;   // 0x54
    ::google::protobuf::string* field12_;   // 0x58
};

// 0x000000014132F960
void Message_14132F960::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional UInt32 field1 = 1;
  if (has_field1()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      1, this->field1(), output);
  }

  // optional UInt32 field2 = 2;
  if (has_field2()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      2, this->field2(), output);
  }

  // optional UInt32 field3 = 3;
  if (has_field3()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      3, this->field3(), output);
  }

  // optional UInt32 field4 = 4;
  if (has_field4()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      4, this->field4(), output);
  }

  // optional UInt32 field5 = 5;
  if (has_field5()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      5, this->field5(), output);
  }

  // optional UInt64 field6 = 6;
  if (has_field6()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      6, this->field6(), output);
  }

  // optional Bool field9 = 9;
  if (has_field9()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      9, this->field9(), output);
  }

  // optional BytesMaybeAliased field12 = 12;
  if (has_field12()) {
    ::google::protobuf::internal::WireFormatLite::WriteBytesMaybeAliased(
      12, this->field12(), output);
  }

  output->WriteRaw(unknown_fields().data(),
                   static_cast<int>(unknown_fields().size()));
}
