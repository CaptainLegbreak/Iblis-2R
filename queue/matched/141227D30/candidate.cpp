// bgs::protocol::TitleIconContentHandle::SerializeWithCachedSizes, as protoc wrote it in content_handle_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/content_handle_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141227D30
void bgs::protocol::TitleIconContentHandle::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.TitleIconContentHandle)
  // optional uint32 title_id = 1;
  if (has_title_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(1, this->title_id(), output);
  }

  // optional .bgs.protocol.ContentHandle content_handle = 2;
  if (has_content_handle()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->content_handle(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.TitleIconContentHandle)
}
