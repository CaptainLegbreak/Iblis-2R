// Blizzard::Telemetry::Fenway::Client::GameplaySettings::MergePartialFromCodedStream, as protoc wrote it in settings_game_gameplay.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_gameplay.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "settings_game_gameplay.ltcg.h"

// 0x0000000140757610
bool Blizzard::Telemetry::Fenway::Client::GameplaySettings::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:Blizzard.Telemetry.Fenway.Client.GameplaySettings)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional bool auto_collect_gold = 1;
      case 1: {
        if (tag == 8) {
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &auto_collect_gold_)));
          set_has_auto_collect_gold();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(16)) goto parse_combat_feedback_text;
        break;
      }

      // optional bool combat_feedback_text = 2;
      case 2: {
        if (tag == 16) {
         parse_combat_feedback_text:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &combat_feedback_text_)));
          set_has_combat_feedback_text();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_selected_default_key_bindings;
        break;
      }

      // optional uint32 selected_default_key_bindings = 3;
      case 3: {
        if (tag == 24) {
         parse_selected_default_key_bindings:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &selected_default_key_bindings_)));
          set_has_selected_default_key_bindings();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(32)) goto parse_item_drop_spacing;
        break;
      }

      // optional uint32 item_drop_spacing = 4;
      case 4: {
        if (tag == 32) {
         parse_item_drop_spacing:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &item_drop_spacing_)));
          set_has_item_drop_spacing();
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
  // @@protoc_insertion_point(parse_success:Blizzard.Telemetry.Fenway.Client.GameplaySettings)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:Blizzard.Telemetry.Fenway.Client.GameplaySettings)
  return false;
#undef DO_
}
