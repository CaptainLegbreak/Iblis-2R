// A protobuf 2.6 generated message's SerializeWithCachedSizes as protoc 2.6.1 writes it..
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_ltcg.h"
#include "google/protobuf/wire_format.h"

class Object_141267B00 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field_18() const { return *field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field_20() const { return *field_20_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint32 field_28() const { return field_28_; }
    inline bool has_field_2c() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint32 field_2c() const { return field_2c_; }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline float field_30() const { return field_30_; }
    inline bool has_field_34() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline float field_34() const { return field_34_; }
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline ::google::protobuf::uint32 field_38() const { return field_38_; }
    inline bool has_field_3c() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline ::google::protobuf::uint32 field_3c() const { return field_3c_; }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline ::google::protobuf::uint32 field_40() const { return field_40_; }
    inline bool has_field_44() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline ::google::protobuf::uint32 field_44() const { return field_44_; }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00000400u) != 0; }
    inline float field_48() const { return field_48_; }
    inline bool has_field_4c() const { return (_has_bits_[0] & 0x00000800u) != 0; }
    inline ::google::protobuf::uint32 field_4c() const { return field_4c_; }
    inline bool has_field_50() const { return (_has_bits_[0] & 0x00001000u) != 0; }
    inline float field_50() const { return field_50_; }
    inline bool has_field_54() const { return (_has_bits_[0] & 0x00002000u) != 0; }
    inline ::google::protobuf::uint32 field_54() const { return field_54_; }
    inline bool has_field_58() const { return (_has_bits_[0] & 0x00004000u) != 0; }
    inline ::google::protobuf::uint32 field_58() const { return field_58_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_18_;   // 0x18
    ::google::protobuf::string* field_20_;   // 0x20
    ::google::protobuf::uint32 field_28_;   // 0x28
    ::google::protobuf::uint32 field_2c_;   // 0x2c
    float field_30_;   // 0x30
    float field_34_;   // 0x34
    ::google::protobuf::uint32 field_38_;   // 0x38
    ::google::protobuf::uint32 field_3c_;   // 0x3c
    ::google::protobuf::uint32 field_40_;   // 0x40
    ::google::protobuf::uint32 field_44_;   // 0x44
    float field_48_;   // 0x48
    ::google::protobuf::uint32 field_4c_;   // 0x4c
    float field_50_;   // 0x50
    ::google::protobuf::uint32 field_54_;   // 0x54
    ::google::protobuf::uint32 field_58_;   // 0x58
};

// 0x0000000141267B00
void Object_141267B00::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional string field_18 = 1;
  if (has_field_18()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      1, this->field_18(), output);
  }

  // optional string field_20 = 2;
  if (has_field_20()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      2, this->field_20(), output);
  }

  // optional uint32 field_28 = 3;
  if (has_field_28()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      3, this->field_28(), output);
  }

  // optional uint32 field_2c = 4;
  if (has_field_2c()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      4, this->field_2c(), output);
  }

  // optional float field_30 = 5;
  if (has_field_30()) {
    ::google::protobuf::internal::WireFormatLite::WriteFloat(5, this->field_30(), output);
  }

  // optional float field_34 = 6;
  if (has_field_34()) {
    ::google::protobuf::internal::WireFormatLite::WriteFloat(6, this->field_34(), output);
  }

  // optional uint32 field_38 = 7;
  if (has_field_38()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      7, this->field_38(), output);
  }

  // optional uint32 field_3c = 8;
  if (has_field_3c()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      8, this->field_3c(), output);
  }

  // optional uint32 field_40 = 9;
  if (has_field_40()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      9, this->field_40(), output);
  }

  // optional uint32 field_44 = 10;
  if (has_field_44()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      10, this->field_44(), output);
  }

  // optional float field_48 = 11;
  if (has_field_48()) {
    ::google::protobuf::internal::WireFormatLite::WriteFloat(11, this->field_48(), output);
  }

  // optional uint32 field_4c = 12;
  if (has_field_4c()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      12, this->field_4c(), output);
  }

  // optional float field_50 = 13;
  if (has_field_50()) {
    ::google::protobuf::internal::WireFormatLite::WriteFloat(13, this->field_50(), output);
  }

  // optional uint32 field_54 = 14;
  if (has_field_54()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      14, this->field_54(), output);
  }

  // optional uint32 field_58 = 15;
  if (has_field_58()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      15, this->field_58(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
