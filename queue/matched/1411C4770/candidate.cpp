// bgs::protocol::game_utilities::v2::client::GetAllValuesForAttributeResponse::SerializeWithCachedSizesToArray, as protoc wrote it in game_utilities_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/api/client/v2/game_utilities_service.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/api/client/v2/game_utilities_service.ltcg.h"

// 0x00000001411C4770
::google::protobuf::uint8* bgs::protocol::game_utilities::v2::client::GetAllValuesForAttributeResponse::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.game_utilities.v2.client.GetAllValuesForAttributeResponse)
  // repeated .bgs.protocol.v2.Variant attribute_value = 1;
  for (int i = 0; i < this->attribute_value_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->attribute_value(i), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.game_utilities.v2.client.GetAllValuesForAttributeResponse)
  return target;
}
