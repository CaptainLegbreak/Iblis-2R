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

class Object_14117EBA0 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline bool field_18() const { return field_18_; }
    inline bool has_field_19() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool field_19() const { return field_19_; }
    inline bool has_field_1a() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool field_1a() const { return field_1a_; }
    inline bool has_field_1c() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::int32 field_1c() const { return field_1c_; }
    inline bool has_field_1b() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline bool field_1b() const { return field_1b_; }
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
    ::google::protobuf::int32 field_1c_;   // 0x1C
};

// 0x000000014117F040
void Object_14117EBA0::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional bool field_18 = 3;
  if (has_field_18()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      3, this->field_18(), output);
  }

  // optional bool field_19 = 4;
  if (has_field_19()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      4, this->field_19(), output);
  }

  // optional bool field_1a = 5;
  if (has_field_1a()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      5, this->field_1a(), output);
  }

  // optional int32 field_1c = 6;
  if (has_field_1c()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(
      6, this->field_1c(), output);
  }

  // optional bool field_1b = 7;
  if (has_field_1b()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      7, this->field_1b(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
