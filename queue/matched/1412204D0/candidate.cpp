// bgs::protocol::presence::v1::QueryResponse::ByteSize, as protoc wrote it in presence_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/presence_service.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/presence_service.ltcg.h"

// 0x00000001412204D0
int bgs::protocol::presence::v1::QueryResponse::ByteSize() const {
  int total_size = 0;

  // repeated .bgs.protocol.presence.v1.Field field = 2;
  total_size += 1 * this->field_size();
  for (int i = 0; i < this->field_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
        this->field(i));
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
