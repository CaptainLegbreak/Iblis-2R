// Blizzard::Telemetry::Fenway::Client::SkillPointUsed::MergePartialFromCodedStream, as protoc wrote it in game_skill_point_used.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_PLAIN
#define IBLIS_KEPT_SkillPointUsed_user_data
#define IBLIS_KEPT_SkillPointUsed_skill_update_details
#define IBLIS_KEPT_SkillPointUsed_inventory_state
#define IBLIS_KEPT_SkillPointUsed_skill_state
#define IBLIS_KEPT_SkillPointUsed_character_details
#define IBLIS_KEPT_SkillPointUsed_game_context
#define IBLIS_INLINED_SkillPointUsed_SkillUpdateDetails_updated_skill
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "google/protobuf/repeated_field.h"
// kept out of line by link-time code generation
namespace Blizzard { namespace Telemetry { namespace Fenway { namespace Client { class StatEntry; }}}}
namespace google {
namespace protobuf {
template <> ::Blizzard::Telemetry::Fenway::Client::StatEntry* RepeatedPtrField< ::Blizzard::Telemetry::Fenway::Client::StatEntry>::Add();   // 0x0000000140725700
}  // namespace protobuf
}  // namespace google

#include "game_skill_point_used.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::UserData>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::UserData* value);   // 0x00000001407130C0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::CharacterDetails>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::CharacterDetails* value);   // 0x0000000140724AF0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::GameContext>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::GameContext* value);   // 0x0000000140724C10
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::SkillPointUsed_SkillUpdateDetails>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::SkillPointUsed_SkillUpdateDetails* value);   // 0x0000000140D733F0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::StatEntry>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::StatEntry* value);   // 0x0000000140724790
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::InventoryState>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::InventoryState* value);   // 0x00000001407248B0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::SkillState>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::SkillState* value);   // 0x00000001407249D0

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x0000000140D72490
bool Blizzard::Telemetry::Fenway::Client::SkillPointUsed::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:Blizzard.Telemetry.Fenway.Client.SkillPointUsed)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional .Blizzard.Telemetry.Fenway.Client.UserData user_data = 1;
      case 1: {
        if (tag == 10) {
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_user_data()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_skill_update_details;
        break;
      }

      // optional .Blizzard.Telemetry.Fenway.Client.SkillPointUsed.SkillUpdateDetails skill_update_details = 2;
      case 2: {
        if (tag == 18) {
         parse_skill_update_details:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_skill_update_details()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_stats;
        break;
      }

      // repeated .Blizzard.Telemetry.Fenway.Client.StatEntry stats = 3;
      case 3: {
        if (tag == 26) {
         parse_stats:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, add_stats()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_stats;
        if (input->ExpectTag(34)) goto parse_inventory_state;
        break;
      }

      // optional .Blizzard.Telemetry.Fenway.Client.InventoryState inventory_state = 4;
      case 4: {
        if (tag == 34) {
         parse_inventory_state:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_inventory_state()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(42)) goto parse_skill_state;
        break;
      }

      // optional .Blizzard.Telemetry.Fenway.Client.SkillState skill_state = 5;
      case 5: {
        if (tag == 42) {
         parse_skill_state:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_skill_state()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(50)) goto parse_character_details;
        break;
      }

      // optional .Blizzard.Telemetry.Fenway.Client.CharacterDetails character_details = 6;
      case 6: {
        if (tag == 50) {
         parse_character_details:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_character_details()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(58)) goto parse_game_context;
        break;
      }

      // optional .Blizzard.Telemetry.Fenway.Client.GameContext game_context = 7;
      case 7: {
        if (tag == 58) {
         parse_game_context:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_game_context()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectAtEnd()) goto success;
        break;
      }

      default: {
      handle_unusual:
        if (tag == 0 ||
            ::google::protobuf::internal::WireFormatLite::GetTagWireType(tag) ==
            ::google::protobuf::internal::WireFormatLite::WIRETYPE_END_GROUP) {
          goto success;
        }
        DO_(::google::protobuf::internal::WireFormat::SkipField(
              input, tag, mutable_unknown_fields()));
        break;
      }
    }
  }
success:
  // @@protoc_insertion_point(parse_success:Blizzard.Telemetry.Fenway.Client.SkillPointUsed)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:Blizzard.Telemetry.Fenway.Client.SkillPointUsed)
  return false;
#undef DO_
}
