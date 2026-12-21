// A protobuf 2.6 generated message's SerializeWithCachedSizes as protoc 2.6.1 writes it (drafted by
// tools/pbserialize.py from the tags and writers of the original).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_ltcg.h"
#include "google/protobuf/wire_format.h"

class Object_140819980 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline bool field_18() const { return field_18_; }
    inline bool has_field_19() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool field_19() const { return field_19_; }
    inline bool has_field_1a() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool field_1a() const { return field_1a_; }
    inline bool has_field_1b() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline bool field_1b() const { return field_1b_; }
    inline bool has_field_1c() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline bool field_1c() const { return field_1c_; }
    inline bool has_field_1d() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline bool field_1d() const { return field_1d_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline const ::google::protobuf::string& field_20() const { return *field_20_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline const ::google::protobuf::string& field_28() const { return *field_28_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    bool field_18_;   // 0x18
    bool field_19_;   // 0x19
    bool field_1a_;   // 0x1A
    bool field_1b_;   // 0x1B
    bool field_1c_;   // 0x1C
    bool field_1d_;   // 0x1D
    ::google::protobuf::string* field_20_;   // 0x20
    ::google::protobuf::string* field_28_;   // 0x28
};

// 0x000000014081A1F0
void Object_140819980::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional bool field_18 = 100;
  if (has_field_18()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      100, this->field_18(), output);
  }

  // optional bool field_19 = 150;
  if (has_field_19()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      150, this->field_19(), output);
  }

  // optional bool field_1a = 200;
  if (has_field_1a()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      200, this->field_1a(), output);
  }

  // optional bool field_1b = 201;
  if (has_field_1b()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      201, this->field_1b(), output);
  }

  // optional bool field_1c = 301;
  if (has_field_1c()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      301, this->field_1c(), output);
  }

  // optional bool field_1d = 401;
  if (has_field_1d()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      401, this->field_1d(), output);
  }

  // optional string field_20 = 501;
  if (has_field_20()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      501, this->field_20(), output);
  }

  // optional string field_28 = 601;
  if (has_field_28()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      601, this->field_28(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
