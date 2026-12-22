// bgs::protocol::BGSFieldOptions::ByteSize, as protoc wrote it in field_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/field_options.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141290160
int bgs::protocol::BGSFieldOptions::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .bgs.protocol.LogOption log = 1;
    if (has_log()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::EnumSize(this->log());
    }

    // optional bool shard_key = 2;
    if (has_shard_key()) {
      total_size += 1 + 1;
    }

    // optional bool fanout_key = 3;
    if (has_fanout_key()) {
      total_size += 1 + 1;
    }

    // optional bool client_instance_key = 4;
    if (has_client_instance_key()) {
      total_size += 1 + 1;
    }

    // optional string realized_enum = 5;
    if (has_realized_enum()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->realized_enum());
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
