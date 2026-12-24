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

// WireFormatLite::StringSize, which our inliner would leave a call where the image has it inlined twice
static __forceinline int StringSizeInline(const ::google::protobuf::string& value) {
  return ::google::protobuf::io::CodedOutputStream::VarintSize32(value.size()) + value.size();
}

class Message_1411404C0 : public ::google::protobuf::Message
{
public:
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    union { ::google::protobuf::uint64 case2_; ::google::protobuf::string* case4_; ::google::protobuf::string* case5_; ::google::protobuf::uint64 case6_; } union_18_;   // 0x18
    ::google::protobuf::uint32 union_18_case_;   // 0x20
};

__forceinline int Message_1411404C0::ByteSize() const {
  int total_size = 0;

  switch (static_cast<int>(union_18_case_)) {
    // optional bool = 1;
    case 1: {
      total_size += 1 + 1;
      break;
    }
    // optional uint64 = 2;
    case 2: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(union_18_.case2_);
      break;
    }
    // optional fixed64 = 3;
    case 3: {
      total_size += 1 + 8;
      break;
    }
    // optional string = 4;
    case 4: {
      total_size += 1 +
        StringSizeInline(*union_18_.case4_);
      break;
    }
    // optional string = 5;
    case 5: {
      total_size += 1 +
        StringSizeInline(*union_18_.case5_);
      break;
    }
    // optional uint64 = 6;
    case 6: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(union_18_.case6_);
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
// 0x00000001411404C0
int WireFormatLite::MessageSizeNoVirtual<Message_1411404C0>(const Message_1411404C0& value)
{
  return LengthDelimitedSize(value.Message_1411404C0::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
