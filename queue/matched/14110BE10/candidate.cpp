// WireFormatLite::MessageSizeNoVirtual for a protobuf 2.6 generated message, out of line, with its ByteSize inlined
// as protoc 2.6.1 writes it (drafted by tools/pbdecode.py from the sizes the original gives each field).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"

class Message_141109CA0 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_141109CA0>(const Message_141109CA0& value);   // 0x0000000141109CA0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_14110BE10 : public ::google::protobuf::Message
{
public:
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    union { Message_141109CA0* case1_; ::google::protobuf::string* case3_; } union_18_;   // 0x18
    ::google::protobuf::uint32 union_18_case_;   // 0x20
};

__forceinline int Message_14110BE10::ByteSize() const {
  int total_size = 0;

  switch (static_cast<int>(union_18_case_)) {
    // optional Message_141109CA0 = 1;
    case 1: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          *union_18_.case1_);
      break;
    }
    // optional fixed32 = 2;
    case 2: {
      total_size += 1 + 4;
      break;
    }
    // optional string = 3;
    case 3: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(*union_18_.case3_);
      break;
    }
    case 0: {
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

namespace google {
namespace protobuf {
namespace internal {

template <>
// 0x000000014110BE10
int WireFormatLite::MessageSizeNoVirtual<Message_14110BE10>(const Message_14110BE10& value)
{
  return LengthDelimitedSize(value.Message_14110BE10::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
