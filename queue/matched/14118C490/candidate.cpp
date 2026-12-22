// A protobuf 2.6 generated message's SerializeWithCachedSizes as protoc 2.6.1 writes it..
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_ltcg.h"
#include "google/protobuf/wire_format.h"

class Object_14118C490 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field_18() const { return *field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field_20() const { return *field_20_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::string& field_28() const { return *field_28_; }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const ::google::protobuf::string& field_30() const { return *field_30_; }
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const ::google::protobuf::string& field_38() const { return *field_38_; }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline const ::google::protobuf::string& field_40() const { return *field_40_; }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline const ::google::protobuf::string& field_48() const { return *field_48_; }
    inline bool has_field_50() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline ::google::protobuf::uint32 field_50() const { return field_50_; }
    inline bool has_field_54() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline ::google::protobuf::uint32 field_54() const { return field_54_; }
    inline bool has_field_58() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline bool field_58() const { return field_58_; }
    inline bool has_field_59() const { return (_has_bits_[0] & 0x00000400u) != 0; }
    inline bool field_59() const { return field_59_; }
    inline bool has_field_5a() const { return (_has_bits_[0] & 0x00000800u) != 0; }
    inline bool field_5a() const { return field_5a_; }
    inline bool has_field_5b() const { return (_has_bits_[0] & 0x00001000u) != 0; }
    inline bool field_5b() const { return field_5b_; }
    inline bool has_field_5c() const { return (_has_bits_[0] & 0x00002000u) != 0; }
    inline bool field_5c() const { return field_5c_; }
    inline bool has_field_5d() const { return (_has_bits_[0] & 0x00004000u) != 0; }
    inline bool field_5d() const { return field_5d_; }
    inline bool has_field_60() const { return (_has_bits_[0] & 0x00008000u) != 0; }
    inline const ::google::protobuf::Message& field_60() const { return field_60_ != NULL ? *field_60_ : *default_instance_->field_60_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Object_14118C490* default_instance_;   // 0x0000000141E0F820
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_18_;   // 0x18
    ::google::protobuf::string* field_20_;   // 0x20
    ::google::protobuf::string* field_28_;   // 0x28
    ::google::protobuf::string* field_30_;   // 0x30
    ::google::protobuf::string* field_38_;   // 0x38
    ::google::protobuf::string* field_40_;   // 0x40
    ::google::protobuf::string* field_48_;   // 0x48
    ::google::protobuf::uint32 field_50_;   // 0x50
    ::google::protobuf::uint32 field_54_;   // 0x54
    bool field_58_;   // 0x58
    bool field_59_;   // 0x59
    bool field_5a_;   // 0x5a
    bool field_5b_;   // 0x5b
    bool field_5c_;   // 0x5c
    bool field_5d_;   // 0x5d
    ::google::protobuf::Message* field_60_;   // 0x60
};

// 0x000000014118C490
void Object_14118C490::SerializeWithCachedSizes(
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

  // optional string field_28 = 3;
  if (has_field_28()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      3, this->field_28(), output);
  }

  // optional string field_30 = 4;
  if (has_field_30()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      4, this->field_30(), output);
  }

  // optional string field_38 = 5;
  if (has_field_38()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      5, this->field_38(), output);
  }

  // optional string field_40 = 6;
  if (has_field_40()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      6, this->field_40(), output);
  }

  // optional string field_48 = 7;
  if (has_field_48()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      7, this->field_48(), output);
  }

  // optional uint32 field_50 = 8;
  if (has_field_50()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      8, this->field_50(), output);
  }

  // optional uint32 field_54 = 9;
  if (has_field_54()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      9, this->field_54(), output);
  }

  // optional bool field_58 = 10;
  if (has_field_58()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      10, this->field_58(), output);
  }

  // optional bool field_59 = 11;
  if (has_field_59()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      11, this->field_59(), output);
  }

  // optional bool field_5a = 12;
  if (has_field_5a()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      12, this->field_5a(), output);
  }

  // optional bool field_5b = 13;
  if (has_field_5b()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      13, this->field_5b(), output);
  }

  // optional bool field_5c = 14;
  if (has_field_5c()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      14, this->field_5c(), output);
  }

  // optional bool field_5d = 15;
  if (has_field_5d()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      15, this->field_5d(), output);
  }

  // optional message field_60 = 16;
  if (has_field_60()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      16, this->field_60(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
