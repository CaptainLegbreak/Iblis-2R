// bgs::protocol::connection::v1::BindRequest::SerializeWithCachedSizesToArray, as protoc wrote it in connection_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/connection_service.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/connection_service.ltcg.h"

// 0x0000000141277120
::google::protobuf::uint8* bgs::protocol::connection::v1::BindRequest::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.connection.v1.BindRequest)
  // repeated fixed32 deprecated_imported_service_hash = 1 [packed = true, deprecated = true];
  if (this->deprecated_imported_service_hash_size() > 0) {
    target = ::google::protobuf::internal::WireFormatLite::WriteTagToArray(
      1,
      ::google::protobuf::internal::WireFormatLite::WIRETYPE_LENGTH_DELIMITED,
      target);
    target = ::google::protobuf::io::CodedOutputStream::WriteVarint32ToArray(
      _deprecated_imported_service_hash_cached_byte_size_, target);
  }
  for (int i = 0; i < this->deprecated_imported_service_hash_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteFixed32NoTagToArray(this->deprecated_imported_service_hash(i), target);
  }

  // repeated .bgs.protocol.connection.v1.BoundService deprecated_exported_service = 2 [deprecated = true];
  for (int i = 0; i < this->deprecated_exported_service_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        2, this->deprecated_exported_service(i), target);
  }

  // repeated .bgs.protocol.connection.v1.BoundService exported_service = 3;
  for (int i = 0; i < this->exported_service_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        3, this->exported_service(i), target);
  }

  // repeated .bgs.protocol.connection.v1.BoundService imported_service = 4;
  for (int i = 0; i < this->imported_service_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        4, this->imported_service(i), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.connection.v1.BindRequest)
  return target;
}
