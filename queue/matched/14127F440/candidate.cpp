// A protobuf 2.6 generated message's SerializeWithCachedSizes as protoc 2.6.1 writes it..
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_ltcg.h"
#include "google/protobuf/wire_format.h"

class Object_14127F440 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::Message& field_18() const { return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool field_20() const { return field_20_; }
    inline bool has_field_21() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool field_21() const { return field_21_; }
    inline bool has_field_22() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline bool field_22() const { return field_22_; }
    inline bool has_field_23() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline bool field_23() const { return field_23_; }
    inline bool has_field_24() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline ::google::protobuf::uint32 field_24() const { return field_24_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline ::google::protobuf::uint64 field_28() const { return field_28_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Object_14127F440* default_instance_;   // 0x0000000141E102E0
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::Message* field_18_;   // 0x18
    bool field_20_;   // 0x20
    bool field_21_;   // 0x21
    bool field_22_;   // 0x22
    bool field_23_;   // 0x23
    ::google::protobuf::uint32 field_24_;   // 0x24
    ::google::protobuf::uint64 field_28_;   // 0x28
};

// 0x000000014127F440
void Object_14127F440::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional message field_18 = 1;
  if (has_field_18()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->field_18(), output);
  }

  // optional bool field_20 = 2;
  if (has_field_20()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      2, this->field_20(), output);
  }

  // optional bool field_21 = 3;
  if (has_field_21()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      3, this->field_21(), output);
  }

  // optional bool field_22 = 4;
  if (has_field_22()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      4, this->field_22(), output);
  }

  // optional bool field_23 = 5;
  if (has_field_23()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      5, this->field_23(), output);
  }

  // optional uint32 field_24 = 6;
  if (has_field_24()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      6, this->field_24(), output);
  }

  // optional uint64 field_28 = 7;
  if (has_field_28()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      7, this->field_28(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
