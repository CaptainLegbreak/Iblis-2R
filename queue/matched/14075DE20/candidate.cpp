// Blizzard::Telemetry::Fenway::Client::UniqueBonusState::MergePartialFromCodedStream, as protoc wrote it in common_attacker_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_PLAIN
#include "common_attacker_state.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "common_attacker_state.ltcg.h"

// 0x000000014075DE20
bool Blizzard::Telemetry::Fenway::Client::UniqueBonusState::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:Blizzard.Telemetry.Fenway.Client.UniqueBonusState)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional bool aura_enchanted = 1;
      case 1: {
        if (tag == 8) {
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &aura_enchanted_)));
          set_has_aura_enchanted();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(16)) goto parse_cursed;
        break;
      }

      // optional bool cursed = 2;
      case 2: {
        if (tag == 16) {
         parse_cursed:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &cursed_)));
          set_has_cursed();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_cold_enchanted;
        break;
      }

      // optional bool cold_enchanted = 3;
      case 3: {
        if (tag == 24) {
         parse_cold_enchanted:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &cold_enchanted_)));
          set_has_cold_enchanted();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(32)) goto parse_extra_fast;
        break;
      }

      // optional bool extra_fast = 4;
      case 4: {
        if (tag == 32) {
         parse_extra_fast:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &extra_fast_)));
          set_has_extra_fast();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(40)) goto parse_fire_enchanted;
        break;
      }

      // optional bool fire_enchanted = 5;
      case 5: {
        if (tag == 40) {
         parse_fire_enchanted:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &fire_enchanted_)));
          set_has_fire_enchanted();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(48)) goto parse_lightning_enchanted;
        break;
      }

      // optional bool lightning_enchanted = 6;
      case 6: {
        if (tag == 48) {
         parse_lightning_enchanted:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &lightning_enchanted_)));
          set_has_lightning_enchanted();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(56)) goto parse_magic_resistant;
        break;
      }

      // optional bool magic_resistant = 7;
      case 7: {
        if (tag == 56) {
         parse_magic_resistant:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &magic_resistant_)));
          set_has_magic_resistant();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(64)) goto parse_mana_burn;
        break;
      }

      // optional bool mana_burn = 8;
      case 8: {
        if (tag == 64) {
         parse_mana_burn:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &mana_burn_)));
          set_has_mana_burn();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(72)) goto parse_multi_shot;
        break;
      }

      // optional bool multi_shot = 9;
      case 9: {
        if (tag == 72) {
         parse_multi_shot:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &multi_shot_)));
          set_has_multi_shot();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(80)) goto parse_spectral_hit;
        break;
      }

      // optional bool spectral_hit = 10;
      case 10: {
        if (tag == 80) {
         parse_spectral_hit:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &spectral_hit_)));
          set_has_spectral_hit();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(88)) goto parse_stone_skin;
        break;
      }

      // optional bool stone_skin = 11;
      case 11: {
        if (tag == 88) {
         parse_stone_skin:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &stone_skin_)));
          set_has_stone_skin();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(96)) goto parse_extra_strong;
        break;
      }

      // optional bool extra_strong = 12;
      case 12: {
        if (tag == 96) {
         parse_extra_strong:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &extra_strong_)));
          set_has_extra_strong();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(104)) goto parse_teleport;
        break;
      }

      // optional bool teleport = 13;
      case 13: {
        if (tag == 104) {
         parse_teleport:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &teleport_)));
          set_has_teleport();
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
  // @@protoc_insertion_point(parse_success:Blizzard.Telemetry.Fenway.Client.UniqueBonusState)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:Blizzard.Telemetry.Fenway.Client.UniqueBonusState)
  return false;
#undef DO_
}
