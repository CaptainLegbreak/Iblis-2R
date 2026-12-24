// Blizzard::Telemetry::Fenway::Client::TradeTransactionCompleted::MergePartialFromCodedStream, as protoc wrote it in item_trade_completed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_PLAIN
#define IBLIS_KEPT_TradeTransactionCompleted_user_data
#define IBLIS_KEPT_TradeTransactionCompleted_game_context
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "google/protobuf/repeated_field.h"
// kept out of line by link-time code generation
namespace Blizzard { namespace Telemetry { namespace Fenway { namespace Client { class Item; }}}}
namespace google {
namespace protobuf {
template <> ::Blizzard::Telemetry::Fenway::Client::Item* RepeatedPtrField< ::Blizzard::Telemetry::Fenway::Client::Item>::Add();   // 0x000000014075D240
}  // namespace protobuf
}  // namespace google

#include "item_trade_completed.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::UserData>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::UserData* value);   // 0x00000001407130C0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::Item>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::Item* value);   // 0x000000014075D120
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::GameContext>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::GameContext* value);   // 0x0000000140724C10

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x0000000140D7DF10
bool Blizzard::Telemetry::Fenway::Client::TradeTransactionCompleted::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:Blizzard.Telemetry.Fenway.Client.TradeTransactionCompleted)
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
        if (input->ExpectTag(18)) goto parse_current_player_item_offer;
        break;
      }

      // repeated .Blizzard.Telemetry.Fenway.Client.Item current_player_item_offer = 2;
      case 2: {
        if (tag == 18) {
         parse_current_player_item_offer:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, add_current_player_item_offer()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_current_player_item_offer;
        if (input->ExpectTag(26)) goto parse_other_player_offer;
        break;
      }

      // repeated .Blizzard.Telemetry.Fenway.Client.Item other_player_offer = 3;
      case 3: {
        if (tag == 26) {
         parse_other_player_offer:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, add_other_player_offer()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_other_player_offer;
        if (input->ExpectTag(32)) goto parse_current_player_gold_offer;
        break;
      }

      // optional uint64 current_player_gold_offer = 4;
      case 4: {
        if (tag == 32) {
         parse_current_player_gold_offer:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &current_player_gold_offer_)));
          set_has_current_player_gold_offer();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(40)) goto parse_other_player_gold_offer;
        break;
      }

      // optional uint64 other_player_gold_offer = 5;
      case 5: {
        if (tag == 40) {
         parse_other_player_gold_offer:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &other_player_gold_offer_)));
          set_has_other_player_gold_offer();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(50)) goto parse_game_context;
        break;
      }

      // optional .Blizzard.Telemetry.Fenway.Client.GameContext game_context = 6;
      case 6: {
        if (tag == 50) {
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
  // @@protoc_insertion_point(parse_success:Blizzard.Telemetry.Fenway.Client.TradeTransactionCompleted)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:Blizzard.Telemetry.Fenway.Client.TradeTransactionCompleted)
  return false;
#undef DO_
}
