// bgs::protocol::SDKServiceOptions::SerializeWithCachedSizes, as protoc wrote it in service_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/service_options.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412BEC60
void bgs::protocol::SDKServiceOptions::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.SDKServiceOptions)
  // optional bool inbound = 1;
  if (has_inbound()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(1, this->inbound(), output);
  }

  // optional bool outbound = 2;
  if (has_outbound()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(2, this->outbound(), output);
  }

  // optional bool use_client_id = 3;
  if (has_use_client_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(3, this->use_client_id(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.SDKServiceOptions)
}
