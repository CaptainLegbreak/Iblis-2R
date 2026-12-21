// A protobuf 2.6 generated message's SerializeWithCachedSizes as protoc 2.6.1 writes it: a oneof holding a uint32
// (field 1) or a message (field 2), then the unknown fields.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_ltcg.h"
#include "google/protobuf/wire_format.h"

class Object_14124D470 : public ::google::protobuf::Message
{
public:
    enum ValueCase {
      kField1 = 1,
      kField2 = 2,
      VALUE_NOT_SET = 0,
    };
    inline bool has_field1() const { return value_case() == kField1; }
    inline ::google::protobuf::uint32 field1() const { return value_.field1_; }
    inline bool has_field2() const { return value_case() == kField2; }
    inline const ::google::protobuf::Message& field2() const { return *value_.field2_; }
    inline ValueCase value_case() const { return static_cast<ValueCase>(_oneof_case_[0]); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    union ValueUnion {
      ::google::protobuf::uint32 field1_;
      ::google::protobuf::Message* field2_;
    } value_;                                   // 0x18
    ::google::protobuf::uint32 _oneof_case_[1]; // 0x20
};

// 0x000000014124D470
void Object_14124D470::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional uint32 field1 = 1;
  if (has_field1()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(1, this->field1(), output);
  }

  // optional message field2 = 2;
  if (has_field2()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->field2(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
