// bgs::protocol::account::v1::CAIS::SerializeWithCachedSizes, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141184EE0
void bgs::protocol::account::v1::CAIS::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.account.v1.CAIS)
  // optional uint32 played_minutes = 1;
  if (has_played_minutes()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(1, this->played_minutes(), output);
  }

  // optional uint32 rested_minutes = 2;
  if (has_rested_minutes()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(2, this->rested_minutes(), output);
  }

  // optional uint64 last_heard_time = 3;
  if (has_last_heard_time()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(3, this->last_heard_time(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.account.v1.CAIS)
}
