// bgs::protocol::account::v2::GameAccountHandle::SerializeWithCachedSizes, as protoc wrote it in game_account_handle.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/game_account_handle.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014127AF40
void bgs::protocol::account::v2::GameAccountHandle::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.account.v2.GameAccountHandle)
  // optional uint64 id = 1;
  if (has_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(1, this->id(), output);
  }

  // optional uint32 title_id = 2;
  if (has_title_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(2, this->title_id(), output);
  }

  // optional uint32 region = 3;
  if (has_region()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(3, this->region(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.account.v2.GameAccountHandle)
}
