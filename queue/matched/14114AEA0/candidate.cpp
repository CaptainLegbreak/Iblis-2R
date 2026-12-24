// WireFormatLite::MessageSizeNoVirtual<bgs::protocol::authentication::v1::VersionInfo>, from google/protobuf/wire_format_lite_inl.h
#include "bgs/low/pb/client/authentication_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

__forceinline int bgs::protocol::authentication::v1::VersionInfo::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint32 number = 1;
    if (has_number()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->number());
    }

    // optional string patch = 2;
    if (has_patch()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->patch());
    }

    // optional bool is_optional = 3;
    if (has_is_optional()) {
      total_size += 1 + 1;
    }

    // optional uint64 kick_time = 4;
    if (has_kick_time()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->kick_time());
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

// 0x000000014114AEA0
template <> int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::authentication::v1::VersionInfo>(
    const ::bgs::protocol::authentication::v1::VersionInfo& value) {
  return LengthDelimitedSize(
      value.::bgs::protocol::authentication::v1::VersionInfo::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
