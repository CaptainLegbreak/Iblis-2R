// WireFormatLite::MessageSizeNoVirtual<bgs::protocol::EmbedHTML>, from google/protobuf/wire_format_lite_inl.h
#include "bgs/low/pb/client/embed_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

__forceinline int bgs::protocol::EmbedHTML::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional string content = 1;
    if (has_content()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->content());
    }

    // optional uint32 width = 2;
    if (has_width()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->width());
    }

    // optional uint32 height = 3;
    if (has_height()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->height());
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

// 0x00000001412AB7E0
template <> int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::EmbedHTML>(
    const ::bgs::protocol::EmbedHTML& value) {
  return LengthDelimitedSize(
      value.::bgs::protocol::EmbedHTML::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
