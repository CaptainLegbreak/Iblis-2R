// A protobuf 2.6 generated message's SerializeWithCachedSizes as protoc 2.6.1 writes it..
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_ltcg.h"
#include "google/protobuf/wire_format.h"

class Object_1411837A0 : public ::google::protobuf::Message
{
public:
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint32 field_20() const { return field_20_; }
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::Message& field_18() const { return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_; }
    inline bool has_field_24() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool field_24() const { return field_24_; }
    inline bool has_field_25() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline bool field_25() const { return field_25_; }
    inline bool has_field_26() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline bool field_26() const { return field_26_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline ::google::protobuf::uint64 field_28() const { return field_28_; }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline const ::google::protobuf::Message& field_30() const { return field_30_ != NULL ? *field_30_ : *default_instance_->field_30_; }
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline ::google::protobuf::uint32 field_38() const { return field_38_; }
    inline bool has_field_27() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline bool field_27() const { return field_27_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Object_1411837A0* default_instance_;   // 0x0000000141E0F880
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::Message* field_18_;   // 0x18
    ::google::protobuf::uint32 field_20_;   // 0x20
    bool field_24_;   // 0x24
    bool field_25_;   // 0x25
    bool field_26_;   // 0x26
    bool field_27_;   // 0x27
    ::google::protobuf::uint64 field_28_;   // 0x28
    ::google::protobuf::Message* field_30_;   // 0x30
    ::google::protobuf::uint32 field_38_;   // 0x38
};

// 0x00000001411837A0
void Object_1411837A0::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional uint32 field_20 = 3;
  if (has_field_20()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      3, this->field_20(), output);
  }

  // optional message field_18 = 4;
  if (has_field_18()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      4, this->field_18(), output);
  }

  // optional bool field_24 = 5;
  if (has_field_24()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      5, this->field_24(), output);
  }

  // optional bool field_25 = 6;
  if (has_field_25()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      6, this->field_25(), output);
  }

  // optional bool field_26 = 7;
  if (has_field_26()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      7, this->field_26(), output);
  }

  // optional uint64 field_28 = 8;
  if (has_field_28()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      8, this->field_28(), output);
  }

  // optional message field_30 = 9;
  if (has_field_30()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      9, this->field_30(), output);
  }

  // optional fixed32 field_38 = 10;
  if (has_field_38()) {
    ::google::protobuf::internal::WireFormatLite::WriteFixed32(
      10, this->field_38(), output);
  }

  // optional bool field_27 = 11;
  if (has_field_27()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      11, this->field_27(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
