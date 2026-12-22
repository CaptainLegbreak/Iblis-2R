// bgs::protocol::SDKServiceOptions::ByteSize, as protoc wrote it in service_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/service_options.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412BEDC0
int bgs::protocol::SDKServiceOptions::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional bool inbound = 1;
    if (has_inbound()) {
      total_size += 1 + 1;
    }

    // optional bool outbound = 2;
    if (has_outbound()) {
      total_size += 1 + 1;
    }

    // optional bool use_client_id = 3;
    if (has_use_client_id()) {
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
