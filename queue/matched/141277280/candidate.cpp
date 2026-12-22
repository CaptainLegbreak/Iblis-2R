// bgs::protocol::connection::v1::BindRequest::ByteSize, as protoc wrote it in connection_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/connection_service.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/connection_service.ltcg.h"

// 0x0000000141277280
int bgs::protocol::connection::v1::BindRequest::ByteSize() const {
  int total_size = 0;

  // repeated fixed32 deprecated_imported_service_hash = 1 [packed = true, deprecated = true];
  {
    int data_size = 0;
    data_size = 4 * this->deprecated_imported_service_hash_size();
    if (data_size > 0) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(data_size);
    }
    GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
    _deprecated_imported_service_hash_cached_byte_size_ = data_size;
    GOOGLE_SAFE_CONCURRENT_WRITES_END();
    total_size += data_size;
  }

  // repeated .bgs.protocol.connection.v1.BoundService deprecated_exported_service = 2 [deprecated = true];
  total_size += 1 * this->deprecated_exported_service_size();
  for (int i = 0; i < this->deprecated_exported_service_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
        this->deprecated_exported_service(i));
  }

  // repeated .bgs.protocol.connection.v1.BoundService exported_service = 3;
  total_size += 1 * this->exported_service_size();
  for (int i = 0; i < this->exported_service_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
        this->exported_service(i));
  }

  // repeated .bgs.protocol.connection.v1.BoundService imported_service = 4;
  total_size += 1 * this->imported_service_size();
  for (int i = 0; i < this->imported_service_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
        this->imported_service(i));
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
