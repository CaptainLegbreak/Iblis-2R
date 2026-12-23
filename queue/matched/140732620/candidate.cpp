// Blizzard::Telemetry::Fenway::Client::ItemChronicleAdded::SerializeWithCachedSizesToArray, as protoc wrote it in item_chronicle_added.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt32
#define IBLIS_KEPT_String
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "item_chronicle_added.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "item_chronicle_added.ltcg.h"

// 0x0000000140732620
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::ItemChronicleAdded::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.ItemChronicleAdded)
  // optional .Blizzard.Telemetry.Fenway.Client.UserData user_data = 1;
  if (has_user_data()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->user_data(), target);
  }

  // optional uint32 entry_id = 2;
  if (has_entry_id()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(2, this->entry_id(), target);
  }

  // optional string entry_type = 3;
  if (has_entry_type()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        3, this->entry_type(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.GameContext game_context = 4;
  if (has_game_context()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        4, this->game_context(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.ItemChronicleAdded)
  return target;
}
