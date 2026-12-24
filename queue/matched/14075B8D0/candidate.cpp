// Blizzard::Telemetry::Fenway::Client::Item::MergePartialFromCodedStream, as protoc wrote it in common_inventory_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_READ
#define IBLIS_POP_LIMIT __forceinline
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "common_inventory_state.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "common_inventory_state.ltcg.h"

// the enum checks, inlined here by link-time code generation
namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
__forceinline bool Item_Quality_IsValid(int value) {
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
__forceinline bool Item_Container_IsValid(int value) {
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
__forceinline bool Item_EquippedSlot_IsValid(int value) {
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
    case 10:
    case 11:
    case 12:
      return true;
    default:
      return false;
  }
}
}
}
}
}

// 0x000000014075B8D0
bool Blizzard::Telemetry::Fenway::Client::Item::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:Blizzard.Telemetry.Fenway.Client.Item)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional uint32 id = 1;
      case 1: {
        if (tag == 8) {
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &id_)));
          set_has_id();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_item_code;
        break;
      }

      // optional string item_code = 2;
      case 2: {
        if (tag == 18) {
         parse_item_code:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, this->mutable_item_code()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            this->item_code(), ::google::protobuf::internal::WireFormat::PARSE, "item_code"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_quality;
        break;
      }

      // optional .Blizzard.Telemetry.Fenway.Client.Item.Quality quality = 3;
      case 3: {
        if (tag == 24) {
         parse_quality:
          int value;
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   int, ::google::protobuf::internal::WireFormatLite::TYPE_ENUM>(
                 input, &value)));
          if (::Blizzard::Telemetry::Fenway::Client::Item_Quality_IsValid(value)) {
            set_quality(static_cast< ::Blizzard::Telemetry::Fenway::Client::Item_Quality >(value));
          } else {
            mutable_unknown_fields()->AddVarint(3, value);
          }
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(32)) goto parse_container;
        break;
      }

      // optional .Blizzard.Telemetry.Fenway.Client.Item.Container container = 4;
      case 4: {
        if (tag == 32) {
         parse_container:
          int value;
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   int, ::google::protobuf::internal::WireFormatLite::TYPE_ENUM>(
                 input, &value)));
          if (::Blizzard::Telemetry::Fenway::Client::Item_Container_IsValid(value)) {
            set_container(static_cast< ::Blizzard::Telemetry::Fenway::Client::Item_Container >(value));
          } else {
            mutable_unknown_fields()->AddVarint(4, value);
          }
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(40)) goto parse_equipped_slot;
        break;
      }

      // optional .Blizzard.Telemetry.Fenway.Client.Item.EquippedSlot equipped_slot = 5;
      case 5: {
        if (tag == 40) {
         parse_equipped_slot:
          int value;
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   int, ::google::protobuf::internal::WireFormatLite::TYPE_ENUM>(
                 input, &value)));
          if (::Blizzard::Telemetry::Fenway::Client::Item_EquippedSlot_IsValid(value)) {
            set_equipped_slot(static_cast< ::Blizzard::Telemetry::Fenway::Client::Item_EquippedSlot >(value));
          } else {
            mutable_unknown_fields()->AddVarint(5, value);
          }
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
  // @@protoc_insertion_point(parse_success:Blizzard.Telemetry.Fenway.Client.Item)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:Blizzard.Telemetry.Fenway.Client.Item)
  return false;
#undef DO_
}
