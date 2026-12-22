// A protobuf 2.6 generated message's ByteSize as protoc 2.6.1 writes it: a oneof holding a uint32 (field 1) or a
// message (field 2, sized by the out-of-line MessageSizeNoVirtual 0x14118E1C0), then the unknown fields.
#include "google/protobuf/io/coded_stream.h"
#include "D2R/Allocator.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"



class Message_14118E1C0 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_14118E1C0>(const Message_14118E1C0& value);   // 0x000000014118E1C0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_14124D5C0 : public ::google::protobuf::Message
{
public:
    enum ValueCase {
      kField1 = 1,
      kField2 = 2,
      VALUE_NOT_SET = 0,
    };
    inline ::google::protobuf::uint32 field1() const { return value_.field1_; }
    inline const Message_14118E1C0& field2() const { return *value_.field2_; }
    inline ValueCase value_case() const { return static_cast<ValueCase>(_oneof_case_[0]); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    union ValueUnion {
      ::google::protobuf::uint32 field1_;
      Message_14118E1C0* field2_;
    } value_;                                   // 0x18
    ::google::protobuf::uint32 _oneof_case_[1]; // 0x20
};

// 0x000000014124D5C0
int Message_14124D5C0::ByteSize() const {
  int total_size = 0;

  switch (value_case()) {
    // optional uint32 field1 = 1;
    case kField1: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field1());
      break;
    }
    // optional .Message_14118E1C0 field2 = 2;
    case kField2: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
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
