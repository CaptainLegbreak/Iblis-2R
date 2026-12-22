// classic::protocol::common_client::v1::limited_time_event::LimitedTimeEventStatus::ByteSize, as protoc wrote it in limited_time_event_common.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "rpc_external/v1/limited_time_event_common.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014141CE80
int classic::protocol::common_client::v1::limited_time_event::LimitedTimeEventStatus::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[1 / 32] & (0xffu << (1 % 32))) {
    // optional uint64 end_epoch = 2;
    if (has_end_epoch()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->end_epoch());
    }

  }
  // repeated .classic.protocol.common_client.v1.limited_time_event.LimitedTimeEventModifier modifier = 1;
  total_size += 1 * this->modifier_size();
  for (int i = 0; i < this->modifier_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
        this->modifier(i));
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
