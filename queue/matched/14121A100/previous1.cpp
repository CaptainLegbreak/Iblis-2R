// A protobuf 2.6 generated message's SerializeWithCachedSizes as protoc 2.6.1 writes it..
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_ltcg.h"
#include "google/protobuf/wire_format.h"

class Object_14121A100 : public ::google::protobuf::Message
{
public:
    inline int field_18_size() const { return field_18_.size(); }
    inline const ::google::protobuf::Message& field_18(int index) const { return field_18_.Get(index); }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint64 field_30() const { return field_30_; }
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::Message& field_38() const { return field_38_ != NULL ? *field_38_ : *default_instance_->field_38_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Object_14121A100* default_instance_;   // 0x0000000141E0FEF0
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::Message > field_18_;   // 0x18
    ::google::protobuf::uint64 field_30_;   // 0x30
    ::google::protobuf::Message* field_38_;   // 0x38
};

// 0x000000014121A100
void Object_14121A100::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // repeated message field_18 = 1;
  for (int i = 0; i < this->field_18_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->field_18(i), output);
  }

  // optional uint64 field_30 = 2;
  if (has_field_30()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      2, this->field_30(), output);
  }

  // optional message field_38 = 3;
  if (has_field_38()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      3, this->field_38(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
