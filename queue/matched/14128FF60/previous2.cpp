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

class Object_14128F980 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::int32 field_18() const { return field_18_; }
    inline bool has_field_1c() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool field_1c() const { return field_1c_; }
    inline bool has_field_1d() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool field_1d() const { return field_1d_; }
    inline bool has_field_1e() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline bool field_1e() const { return field_1e_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const ::google::protobuf::string& field_20() const { return *field_20_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::int32 field_18_;   // 0x18
    bool field_1c_;   // 0x1C
    bool field_1d_;   // 0x1D
    bool field_1e_;   // 0x1E
    ::google::protobuf::string* field_20_;   // 0x20
};

// 0x000000014128FF60
void Object_14128F980::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional int32 field_18 = 1;
  if (has_field_18()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(
      1, this->field_18(), output);
  }

  // optional bool field_1c = 2;
  if (has_field_1c()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      2, this->field_1c(), output);
  }

  // optional bool field_1d = 3;
  if (has_field_1d()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      3, this->field_1d(), output);
  }

  // optional bool field_1e = 4;
  if (has_field_1e()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      4, this->field_1e(), output);
  }

  // optional string field_20 = 5;
  if (has_field_20()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      5, this->field_20(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
