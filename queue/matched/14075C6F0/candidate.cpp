// Blizzard::Telemetry::Fenway::Client::InventoryState::MergePartialFromCodedStream, as protoc wrote it in common_inventory_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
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

#include "common_inventory_state.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::Item>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::Item* value);   // 0x000000014075D120

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x000000014075C6F0
bool Blizzard::Telemetry::Fenway::Client::InventoryState::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:Blizzard.Telemetry.Fenway.Client.InventoryState)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // repeated .Blizzard.Telemetry.Fenway.Client.Item items = 1;
      case 1: {
        if (tag == 10) {
         parse_items:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, add_items()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(10)) goto parse_items;
        if (input->ExpectTag(16)) goto parse_gold_carried;
        break;
      }

      // optional uint64 gold_carried = 2;
      case 2: {
        if (tag == 16) {
         parse_gold_carried:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &gold_carried_)));
          set_has_gold_carried();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_gold_bank;
        break;
      }

      // optional uint64 gold_bank = 3;
      case 3: {
        if (tag == 24) {
         parse_gold_bank:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &gold_bank_)));
          set_has_gold_bank();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(32)) goto parse_charm_count;
        break;
      }

      // optional uint32 charm_count = 4;
      case 4: {
        if (tag == 32) {
         parse_charm_count:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &charm_count_)));
          set_has_charm_count();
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
  // @@protoc_insertion_point(parse_success:Blizzard.Telemetry.Fenway.Client.InventoryState)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:Blizzard.Telemetry.Fenway.Client.InventoryState)
  return false;
#undef DO_
}
