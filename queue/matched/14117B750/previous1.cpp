// A protobuf 2.6 generated message's SerializeWithCachedSizes as protoc 2.6.1 writes it..
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_ltcg.h"
#include "google/protobuf/wire_format.h"

class Object_14117B750 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint64 field_18() const { return field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::Message& field_20() const { return field_20_ != NULL ? *field_20_ : *default_instance_->field_20_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::Message& field_28() const { return field_28_ != NULL ? *field_28_ : *default_instance_->field_28_; }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const ::google::protobuf::Message& field_30() const { return field_30_ != NULL ? *field_30_ : *default_instance_->field_30_; }
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const ::google::protobuf::Message& field_38() const { return field_38_ != NULL ? *field_38_ : *default_instance_->field_38_; }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline const ::google::protobuf::Message& field_40() const { return field_40_ != NULL ? *field_40_ : *default_instance_->field_40_; }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline ::google::protobuf::uint64 field_48() const { return field_48_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Object_14117B750* default_instance_;   // 0x0000000141E0F928
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint64 field_18_;   // 0x18
    ::google::protobuf::Message* field_20_;   // 0x20
    ::google::protobuf::Message* field_28_;   // 0x28
    ::google::protobuf::Message* field_30_;   // 0x30
    ::google::protobuf::Message* field_38_;   // 0x38
    ::google::protobuf::Message* field_40_;   // 0x40
    ::google::protobuf::uint64 field_48_;   // 0x48
};

// 0x000000014117B750
void Object_14117B750::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional uint64 field_18 = 1;
  if (has_field_18()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      1, this->field_18(), output);
  }

  // optional message field_20 = 2;
  if (has_field_20()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->field_20(), output);
  }

  // optional message field_28 = 3;
  if (has_field_28()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      3, this->field_28(), output);
  }

  // optional message field_30 = 4;
  if (has_field_30()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      4, this->field_30(), output);
  }

  // optional message field_38 = 5;
  if (has_field_38()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      5, this->field_38(), output);
  }

  // optional message field_40 = 6;
  if (has_field_40()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      6, this->field_40(), output);
  }

  // optional uint64 field_48 = 7;
  if (has_field_48()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      7, this->field_48(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
