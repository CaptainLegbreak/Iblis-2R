// Blizzard::Telemetry::Fenway::Client::AttackerState::MergePartialFromCodedStream, as protoc wrote it in common_attacker_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_READ
#define IBLIS_POP_LIMIT __forceinline
#define IBLIS_KEPT_AttackerState_skill_state
#define IBLIS_KEPT_AttackerState_inventory_state
#define IBLIS_KEPT_AttackerState_unique_bonuses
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

#include "common_attacker_state.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::StatEntry>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::StatEntry* value);   // 0x0000000140724790
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::SkillState>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::SkillState* value);   // 0x00000001407249D0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::InventoryState>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::InventoryState* value);   // 0x00000001407248B0

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// the enum checks, inlined here by link-time code generation
namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
__forceinline bool AttackerState_AttackerType_IsValid(int value) {
  switch(value) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
      return true;
    default:
      return false;
  }
}
}
}
}
}

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
__forceinline bool AttackerState_ChampionBonus_IsValid(int value) {
  switch(value) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
      return true;
    default:
      return false;
  }
}
}
}
}
}

// 0x000000014075F160
bool Blizzard::Telemetry::Fenway::Client::AttackerState::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:Blizzard.Telemetry.Fenway.Client.AttackerState)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional uint32 attacker_id = 1;
      case 1: {
        if (tag == 8) {
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &attacker_id_)));
          set_has_attacker_id();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_attacker_name;
        break;
      }

      // optional string attacker_name = 2;
      case 2: {
        if (tag == 18) {
         parse_attacker_name:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, this->mutable_attacker_name()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            this->attacker_name(), ::google::protobuf::internal::WireFormat::PARSE, "attacker_name"));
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
        if (input->ExpectTag(34)) goto parse_skill_state;
        break;
      }

      // optional .Blizzard.Telemetry.Fenway.Client.SkillState skill_state = 4;
      case 4: {
        if (tag == 34) {
         parse_skill_state:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_skill_state()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(42)) goto parse_inventory_state;
        break;
      }

      // optional .Blizzard.Telemetry.Fenway.Client.InventoryState inventory_state = 5;
      case 5: {
        if (tag == 42) {
         parse_inventory_state:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_inventory_state()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(48)) goto parse_attacker_type;
        break;
      }

      // optional .Blizzard.Telemetry.Fenway.Client.AttackerState.AttackerType attacker_type = 6;
      case 6: {
        if (tag == 48) {
         parse_attacker_type:
          int value;
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   int, ::google::protobuf::internal::WireFormatLite::TYPE_ENUM>(
                 input, &value)));
          if (::Blizzard::Telemetry::Fenway::Client::AttackerState_AttackerType_IsValid(value)) {
            set_attacker_type(static_cast< ::Blizzard::Telemetry::Fenway::Client::AttackerState_AttackerType >(value));
          } else {
            mutable_unknown_fields()->AddVarint(6, value);
          }
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(56)) goto parse_champion_bonus;
        break;
      }

      // optional .Blizzard.Telemetry.Fenway.Client.AttackerState.ChampionBonus champion_bonus = 7;
      case 7: {
        if (tag == 56) {
         parse_champion_bonus:
          int value;
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   int, ::google::protobuf::internal::WireFormatLite::TYPE_ENUM>(
                 input, &value)));
          if (::Blizzard::Telemetry::Fenway::Client::AttackerState_ChampionBonus_IsValid(value)) {
            set_champion_bonus(static_cast< ::Blizzard::Telemetry::Fenway::Client::AttackerState_ChampionBonus >(value));
          } else {
            mutable_unknown_fields()->AddVarint(7, value);
          }
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(66)) goto parse_unique_bonuses;
        break;
      }

      // optional .Blizzard.Telemetry.Fenway.Client.UniqueBonusState unique_bonuses = 8;
      case 8: {
        if (tag == 66) {
         parse_unique_bonuses:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_unique_bonuses()));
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
  // @@protoc_insertion_point(parse_success:Blizzard.Telemetry.Fenway.Client.AttackerState)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:Blizzard.Telemetry.Fenway.Client.AttackerState)
  return false;
#undef DO_
}
