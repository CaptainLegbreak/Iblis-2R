// bgs::protocol::block_list::v1::client::UnblockPlayerRequest::SerializeWithCachedSizes, as protoc wrote it in block_list_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v1/block_list_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014122E0F0
void bgs::protocol::block_list::v1::client::UnblockPlayerRequest::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.block_list.v1.client.UnblockPlayerRequest)
  // optional .bgs.protocol.block_list.v1.client.UnblockPlayerOptions options = 2;
  if (has_options()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->options(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.block_list.v1.client.UnblockPlayerRequest)
}
