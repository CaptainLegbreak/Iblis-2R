// A protobuf 2.6 generated message's SerializeWithCachedSizes as protoc 2.6.1 writes it..
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_ltcg.h"
#include "google/protobuf/wire_format.h"

class Object_1412BE350 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field_18() const { return *field_18_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint32 field_28() const { return field_28_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::string& field_20() const { return *field_20_; }
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline bool field_38() const { return field_38_; }
    inline bool has_field_2c() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::int32 field_2c() const { return field_2c_; }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline const ::google::protobuf::string& field_30() const { return *field_30_; }
    inline bool has_field_39() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline bool field_39() const { return field_39_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_18_;   // 0x18
    ::google::protobuf::string* field_20_;   // 0x20
    ::google::protobuf::uint32 field_28_;   // 0x28
    ::google::protobuf::int32 field_2c_;   // 0x2c
    ::google::protobuf::string* field_30_;   // 0x30
    bool field_38_;   // 0x38
    bool field_39_;   // 0x39
};

// 0x00000001412BE350
void Object_1412BE350::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional string field_18 = 1;
  if (has_field_18()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      1, this->field_18(), output);
  }

  // optional uint32 field_28 = 4;
  if (has_field_28()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      4, this->field_28(), output);
  }

  // optional string field_20 = 5;
  if (has_field_20()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      5, this->field_20(), output);
  }

  // optional bool field_38 = 6;
  if (has_field_38()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      6, this->field_38(), output);
  }

  // optional int32 field_2c = 7;
  if (has_field_2c()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(
      7, this->field_2c(), output);
  }

  // optional string field_30 = 8;
  if (has_field_30()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      8, this->field_30(), output);
  }

  // optional bool field_39 = 9;
  if (has_field_39()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      9, this->field_39(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
