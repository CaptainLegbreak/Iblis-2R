// WireFormatLite::MessageSizeNoVirtual<bgs::protocol::ProcessId>, from google/protobuf/wire_format_lite_inl.h
#include "bgs/low/pb/client/rpc_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

__forceinline int bgs::protocol::ProcessId::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // required uint32 label = 1;
    if (has_label()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->label());
    }

    // required uint32 epoch = 2;
    if (has_epoch()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->epoch());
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

// 0x00000001411281E0
template <> int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::ProcessId>(
    const ::bgs::protocol::ProcessId& value) {
  return LengthDelimitedSize(
      value.::bgs::protocol::ProcessId::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
