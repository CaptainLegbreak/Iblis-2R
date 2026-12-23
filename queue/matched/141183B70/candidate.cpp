// bgs::protocol::account::v1::GameSessionInfo::ByteSize, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::account::v1::GameSessionLocation>(const ::bgs::protocol::account::v1::GameSessionLocation& value);   // 0x0000000141190260
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::account::v1::IgrId>(const ::bgs::protocol::account::v1::IgrId& value);   // 0x00000001411903C0

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x0000000141183B70
int bgs::protocol::account::v1::GameSessionInfo::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint32 start_time = 3 [deprecated = true];
    if (has_start_time()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->start_time());
    }

    // read once here, as the image does (LTCG); protoc has this->x() below
    const GameSessionInfo* default_instance = default_instance_;
    // optional .bgs.protocol.account.v1.GameSessionLocation location = 4;
    if (has_location()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          (location_ != NULL ? *location_ : *default_instance->location_));
    }

    // optional bool has_benefactor = 5;
    if (has_has_benefactor()) {
      total_size += 1 + 1;
    }

    // optional bool is_using_igr = 6;
    if (has_is_using_igr()) {
      total_size += 1 + 1;
    }

    // optional bool parental_controls_active = 7;
    if (has_parental_controls_active()) {
      total_size += 1 + 1;
    }

    // optional uint64 start_time_sec = 8;
    if (has_start_time_sec()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->start_time_sec());
    }

    // optional .bgs.protocol.account.v1.IgrId igr_id = 9;
    if (has_igr_id()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          (igr_id_ != NULL ? *igr_id_ : *default_instance->igr_id_));
    }

    // optional fixed32 platform_id = 10;
    if (has_platform_id()) {
      total_size += 1 + 4;
    }

  }
  if (_has_bits_[8 / 32] & (0xffu << (8 % 32))) {
    // optional bool igr_paid = 11;
    if (has_igr_paid()) {
      total_size += 1 + 1;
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
