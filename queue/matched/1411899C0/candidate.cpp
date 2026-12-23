// bgs::protocol::account::v1::AuthorizedData::SerializeWithCachedSizesToArray, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_String
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411899C0
::google::protobuf::uint8* bgs::protocol::account::v1::AuthorizedData::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.account.v1.AuthorizedData)
  // optional string data = 1;
  if (has_data()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        1, this->data(), target);
  }

  // repeated uint32 license = 2;
  for (int i = 0; i < this->license_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteUInt32ToArray(2, this->license(i), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.account.v1.AuthorizedData)
  return target;
}
