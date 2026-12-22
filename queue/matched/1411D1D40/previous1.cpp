// A protobuf 2.6 generated message's ByteSize as protoc 2.6.1 writes it: an optional string, then a oneof holding
// an int64 (field 10) or one of three strings (fields 11 to 13), then the unknown fields.
#include "google/protobuf/io/coded_stream.h"
#include "D2R/Allocator.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"



class Message_1411D1D40 : public ::google::protobuf::Message
{
public:
    enum ValueCase {
      kField10 = 10,
      kField11 = 11,
      kField12 = 12,
      kField13 = 13,
      VALUE_NOT_SET = 0,
    };
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field1() const { return *field1_; }
    inline ::google::protobuf::int64 field10() const { return value_.field10_; }
    inline const ::google::protobuf::string& field11() const { return *value_.field11_; }
    inline const ::google::protobuf::string& field12() const { return *value_.field12_; }
    inline const ::google::protobuf::string& field13() const { return *value_.field13_; }
    inline ValueCase value_case() const { return static_cast<ValueCase>(_oneof_case_[0]); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field1_;        // 0x18
    union ValueUnion {
      ::google::protobuf::int64 field10_;
      ::google::protobuf::string* field11_;
      ::google::protobuf::string* field12_;
      ::google::protobuf::string* field13_;
    } value_;                                   // 0x20
    ::google::protobuf::uint32 _oneof_case_[1]; // 0x28
};

// 0x00000001411D1D40
int Message_1411D1D40::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional string field1 = 1;
    if (has_field1()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field1());
    }

  }
  switch (value_case()) {
    // optional int64 field10 = 10;
    case kField10: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int64Size(
          this->field10());
      break;
    }
    // optional string field11 = 11;
    case kField11: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field11());
      break;
    }
    // optional string field12 = 12;
    case kField12: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field12());
      break;
    }
    // optional string field13 = 13;
    case kField13: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field13());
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
