// bgs::protocol::resources::v1::GetTitleIconsRequest::SerializeWithCachedSizes, as protoc wrote it in resource_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/resource_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141224820
void bgs::protocol::resources::v1::GetTitleIconsRequest::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.resources.v1.GetTitleIconsRequest)
  // repeated uint32 title_ids = 1 [packed = true];
  if (this->title_ids_size() > 0) {
    ::google::protobuf::internal::WireFormatLite::WriteTag(1, ::google::protobuf::internal::WireFormatLite::WIRETYPE_LENGTH_DELIMITED, output);
    output->WriteVarint32(_title_ids_cached_byte_size_);
  }
  for (int i = 0; i < this->title_ids_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32NoTag(
      this->title_ids(i), output);
  }

  // optional uint32 usage = 2;
  if (has_usage()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(2, this->usage(), output);
  }

  // optional uint32 version = 3;
  if (has_version()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(3, this->version(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.resources.v1.GetTitleIconsRequest)
}
