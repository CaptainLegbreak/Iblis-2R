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

class Object_140743E00 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::Message& field_18() const { return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::int32 field_20() const { return field_20_; }
    inline bool has_field_24() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::int32 field_24() const { return field_24_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::int32 field_28() const { return field_28_; }
    inline bool has_field_2c() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::int32 field_2c() const { return field_2c_; }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline ::google::protobuf::int32 field_30() const { return field_30_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Object_140743E00* default_instance_;   // 0x0000000141DDCE30
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::Message* field_18_;   // 0x18
    ::google::protobuf::int32 field_20_;   // 0x20
    ::google::protobuf::int32 field_24_;   // 0x24
    ::google::protobuf::int32 field_28_;   // 0x28
    ::google::protobuf::int32 field_2c_;   // 0x2C
    ::google::protobuf::int32 field_30_;   // 0x30
};

// 0x0000000140744280
void Object_140743E00::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional message field_18 = 1;
  if (has_field_18()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->field_18(), output);
  }

  // optional int32 field_20 = 2;
  if (has_field_20()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(
      2, this->field_20(), output);
  }

  // optional int32 field_24 = 3;
  if (has_field_24()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(
      3, this->field_24(), output);
  }

  // optional int32 field_28 = 4;
  if (has_field_28()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(
      4, this->field_28(), output);
  }

  // optional int32 field_2c = 5;
  if (has_field_2c()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(
      5, this->field_2c(), output);
  }

  // optional int32 field_30 = 6;
  if (has_field_30()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(
      6, this->field_30(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
