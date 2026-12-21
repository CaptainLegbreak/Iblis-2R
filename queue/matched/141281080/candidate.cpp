// A protobuf 2.6 generated message's ByteSize as protoc 2.6.1 writes it: a oneof holding a string (field 1) or a
// uint32 (field 2), then the unknown fields (wire_format_ltcg.h keeps the running total in r8, as LTCG did).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"

class Message_141281080 : public ::google::protobuf::Message
{
public:
    enum ValueCase {
      kField1 = 1,
      kField2 = 2,
      VALUE_NOT_SET = 0,
    };
    inline const ::google::protobuf::string& field1() const { return *value_.field1_; }
    inline ::google::protobuf::uint32 field2() const { return value_.field2_; }
    inline ValueCase value_case() const { return static_cast<ValueCase>(_oneof_case_[0]); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    union ValueUnion {
      ::google::protobuf::string* field1_;
      ::google::protobuf::uint32 field2_;
    } value_;                                   // 0x18
    ::google::protobuf::uint32 _oneof_case_[1]; // 0x20
};

// 0x0000000141281080
int Message_141281080::ByteSize() const {
  int total_size = 0;

  switch (value_case()) {
    // optional string field1 = 1;
    case kField1: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field1());
      break;
    }
    // optional uint32 field2 = 2;
    case kField2: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field2());
      break;
    }
    case VALUE_NOT_SET: {
      break;
    }
  }
  if (!unknown_fields().empty()) {
    total_size +=
      ::google::protobuf::internal::WireFormat::ComputeUnknownFieldsSize(
        unknown_fields());
  }
  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
