// A protobuf 2.6 generated message's SerializeWithCachedSizes as protoc 2.6.1 writes it..
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_ltcg.h"
#include "google/protobuf/wire_format.h"

class Object_141268D70 : public ::google::protobuf::Message
{
public:
    inline int field_18_size() const { return field_18_.size(); }
    inline const ::google::protobuf::Message& field_18(int index) const { return field_18_.Get(index); }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint32 field_30() const { return field_30_; }
    inline bool has_field_34() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint32 field_34() const { return field_34_; }
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint32 field_38() const { return field_38_; }
    inline bool has_field_3c() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline float field_3c() const { return field_3c_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::Message > field_18_;   // 0x18
    ::google::protobuf::uint32 field_30_;   // 0x30
    ::google::protobuf::uint32 field_34_;   // 0x34
    ::google::protobuf::uint32 field_38_;   // 0x38
    float field_3c_;   // 0x3c
};

// 0x0000000141268D70
void Object_141268D70::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // repeated message field_18 = 1;
  for (int i = 0; i < this->field_18_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->field_18(i), output);
  }

  // optional uint32 field_30 = 2;
  if (has_field_30()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      2, this->field_30(), output);
  }

  // optional uint32 field_34 = 3;
  if (has_field_34()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      3, this->field_34(), output);
  }

  // optional uint32 field_38 = 4;
  if (has_field_38()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      4, this->field_38(), output);
  }

  // optional float field_3c = 5;
  if (has_field_3c()) {
    ::google::protobuf::internal::WireFormatLite::WriteFloat(5, this->field_3c(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
