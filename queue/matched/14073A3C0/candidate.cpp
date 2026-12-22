// Blizzard::Telemetry::Fenway::Client::ItemBought::MergePartialFromCodedStream, as protoc wrote it in item_bought.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "item_bought.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "item_bought.ltcg.h"

// 0x000000014073A3C0
bool Blizzard::Telemetry::Fenway::Client::ItemBought::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:Blizzard.Telemetry.Fenway.Client.ItemBought)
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
        if (input->ExpectTag(18)) goto parse_item_details;
        break;
      }

      // optional .Blizzard.Telemetry.Fenway.Client.ItemDetails item_details = 2;
      case 2: {
        if (tag == 18) {
         parse_item_details:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_item_details()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_game_context;
        break;
      }

      // optional .Blizzard.Telemetry.Fenway.Client.GameContext game_context = 3;
      case 3: {
        if (tag == 26) {
         parse_game_context:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_game_context()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(32)) goto parse_purchase_price;
        break;
      }

      // optional uint64 purchase_price = 4;
      case 4: {
        if (tag == 32) {
         parse_purchase_price:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &purchase_price_)));
          set_has_purchase_price();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(40)) goto parse_gamble;
        break;
      }

      // optional bool gamble = 5;
      case 5: {
        if (tag == 40) {
         parse_gamble:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &gamble_)));
          set_has_gamble();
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
  // @@protoc_insertion_point(parse_success:Blizzard.Telemetry.Fenway.Client.ItemBought)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:Blizzard.Telemetry.Fenway.Client.ItemBought)
  return false;
#undef DO_
}
