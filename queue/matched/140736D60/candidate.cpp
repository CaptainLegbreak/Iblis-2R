// Blizzard::Telemetry::Fenway::Client::ItemTransmogrified::MergePartialFromCodedStream, as protoc wrote it in item_transmogrified.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_PLAIN
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "google/protobuf/repeated_field.h"
// kept out of line by link-time code generation
namespace Blizzard { namespace Telemetry { namespace Fenway { namespace Client { class ItemDetails; }}}}
namespace google {
namespace protobuf {
template <> ::Blizzard::Telemetry::Fenway::Client::ItemDetails* RepeatedPtrField< ::Blizzard::Telemetry::Fenway::Client::ItemDetails>::Add();   // 0x0000000140228CC0
}  // namespace protobuf
}  // namespace google

#include "item_transmogrified.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::UserData>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::UserData* value);   // 0x00000001407130C0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::GameContext>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::GameContext* value);   // 0x0000000140724C10
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::ItemDetails>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::ItemDetails* value);   // 0x0000000140737960

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x0000000140736D60
bool Blizzard::Telemetry::Fenway::Client::ItemTransmogrified::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:Blizzard.Telemetry.Fenway.Client.ItemTransmogrified)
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
        if (input->ExpectTag(18)) goto parse_game_context;
        break;
      }

      // optional .Blizzard.Telemetry.Fenway.Client.GameContext game_context = 2;
      case 2: {
        if (tag == 18) {
         parse_game_context:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_game_context()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_input_items;
        break;
      }

      // repeated .Blizzard.Telemetry.Fenway.Client.ItemDetails input_items = 3;
      case 3: {
        if (tag == 26) {
         parse_input_items:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, add_input_items()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_input_items;
        if (input->ExpectTag(34)) goto parse_output_item;
        break;
      }

      // optional .Blizzard.Telemetry.Fenway.Client.ItemDetails output_item = 4;
      case 4: {
        if (tag == 34) {
         parse_output_item:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_output_item()));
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
  // @@protoc_insertion_point(parse_success:Blizzard.Telemetry.Fenway.Client.ItemTransmogrified)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:Blizzard.Telemetry.Fenway.Client.ItemTransmogrified)
  return false;
#undef DO_
}
