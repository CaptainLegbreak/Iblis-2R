// bgs::protocol::account::v1::ResolveAccountRequest::SerializeWithCachedSizes, as protoc wrote it in account_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014120ED60
void bgs::protocol::account::v1::ResolveAccountRequest::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.account.v1.ResolveAccountRequest)
  // optional .bgs.protocol.account.v1.AccountReference ref = 1;
  if (has_ref()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->ref(), output);
  }

  // optional bool fetch_id = 12;
  if (has_fetch_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(12, this->fetch_id(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.account.v1.ResolveAccountRequest)
}
