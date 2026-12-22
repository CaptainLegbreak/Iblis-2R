// A protobuf 2.6 generated message's SerializeWithCachedSizes as protoc 2.6.1 writes it..
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_ltcg.h"
#include "google/protobuf/wire_format.h"

class Object_14117D7C0 : public ::google::protobuf::Message
{
public:
    inline int field_18_size() const { return field_18_.size(); }
    inline const ::google::protobuf::Message& field_18(int index) const { return field_18_.Get(index); }
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint32 field_38() const { return field_38_; }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::string& field_30() const { return *field_30_; }
    inline bool has_field_3c() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint32 field_3c() const { return field_3c_; }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const ::google::protobuf::string& field_40() const { return *field_40_; }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline const ::google::protobuf::string& field_48() const { return *field_48_; }
    inline bool has_field_50() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline bool field_50() const { return field_50_; }
    inline bool has_field_51() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline bool field_51() const { return field_51_; }
    inline bool has_field_52() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline bool field_52() const { return field_52_; }
    inline bool has_field_54() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline ::google::protobuf::int32 field_54() const { return field_54_; }
    inline bool has_field_58() const { return (_has_bits_[0] & 0x00000400u) != 0; }
    inline const ::google::protobuf::string& field_58() const { return *field_58_; }
    inline bool has_field_53() const { return (_has_bits_[0] & 0x00000800u) != 0; }
    inline bool field_53() const { return field_53_; }
    inline bool has_field_64() const { return (_has_bits_[0] & 0x00001000u) != 0; }
    inline bool field_64() const { return field_64_; }
    inline bool has_field_65() const { return (_has_bits_[0] & 0x00002000u) != 0; }
    inline bool field_65() const { return field_65_; }
    inline bool has_field_60() const { return (_has_bits_[0] & 0x00004000u) != 0; }
    inline ::google::protobuf::uint32 field_60() const { return field_60_; }
    inline bool has_field_68() const { return (_has_bits_[0] & 0x00008000u) != 0; }
    inline const ::google::protobuf::string& field_68() const { return *field_68_; }
    inline bool has_field_70() const { return (_has_bits_[0] & 0x00010000u) != 0; }
    inline const ::google::protobuf::string& field_70() const { return *field_70_; }
    inline bool has_field_66() const { return (_has_bits_[0] & 0x00020000u) != 0; }
    inline bool field_66() const { return field_66_; }
    inline bool has_field_78() const { return (_has_bits_[0] & 0x00040000u) != 0; }
    inline const ::google::protobuf::Message& field_78() const { return field_78_ != NULL ? *field_78_ : *default_instance_->field_78_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Object_14117D7C0* default_instance_;   // 0x0000000141E0F908
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::Message > field_18_;   // 0x18
    ::google::protobuf::string* field_30_;   // 0x30
    ::google::protobuf::uint32 field_38_;   // 0x38
    ::google::protobuf::uint32 field_3c_;   // 0x3c
    ::google::protobuf::string* field_40_;   // 0x40
    ::google::protobuf::string* field_48_;   // 0x48
    bool field_50_;   // 0x50
    bool field_51_;   // 0x51
    bool field_52_;   // 0x52
    bool field_53_;   // 0x53
    ::google::protobuf::int32 field_54_;   // 0x54
    ::google::protobuf::string* field_58_;   // 0x58
    ::google::protobuf::uint32 field_60_;   // 0x60
    bool field_64_;   // 0x64
    bool field_65_;   // 0x65
    bool field_66_;   // 0x66
    ::google::protobuf::string* field_68_;   // 0x68
    ::google::protobuf::string* field_70_;   // 0x70
    ::google::protobuf::Message* field_78_;   // 0x78
};

// 0x000000014117D7C0
void Object_14117D7C0::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // repeated message field_18 = 3;
  for (int i = 0; i < this->field_18_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      3, this->field_18(i), output);
  }

  // optional fixed32 field_38 = 4;
  if (has_field_38()) {
    ::google::protobuf::internal::WireFormatLite::WriteFixed32(
      4, this->field_38(), output);
  }

  // optional string field_30 = 5;
  if (has_field_30()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      5, this->field_30(), output);
  }

  // optional uint32 field_3c = 6;
  if (has_field_3c()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      6, this->field_3c(), output);
  }

  // optional string field_40 = 7;
  if (has_field_40()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      7, this->field_40(), output);
  }

  // optional string field_48 = 8;
  if (has_field_48()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      8, this->field_48(), output);
  }

  // optional bool field_50 = 9;
  if (has_field_50()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      9, this->field_50(), output);
  }

  // optional bool field_51 = 10;
  if (has_field_51()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      10, this->field_51(), output);
  }

  // optional bool field_52 = 11;
  if (has_field_52()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      11, this->field_52(), output);
  }

  // optional int32 field_54 = 12;
  if (has_field_54()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(
      12, this->field_54(), output);
  }

  // optional string field_58 = 13;
  if (has_field_58()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      13, this->field_58(), output);
  }

  // optional bool field_53 = 14;
  if (has_field_53()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      14, this->field_53(), output);
  }

  // optional bool field_64 = 15;
  if (has_field_64()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      15, this->field_64(), output);
  }

  // optional bool field_65 = 17;
  if (has_field_65()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      17, this->field_65(), output);
  }

  // optional uint32 field_60 = 18;
  if (has_field_60()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      18, this->field_60(), output);
  }

  // optional string field_68 = 19;
  if (has_field_68()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      19, this->field_68(), output);
  }

  // optional string field_70 = 20;
  if (has_field_70()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      20, this->field_70(), output);
  }

  // optional bool field_66 = 21;
  if (has_field_66()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      21, this->field_66(), output);
  }

  // optional message field_78 = 22;
  if (has_field_78()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      22, this->field_78(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
