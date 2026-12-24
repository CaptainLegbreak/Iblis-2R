// bgs::protocol::GetEventOptions::MergePartialFromCodedStream, as protoc wrote it in event_view_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_READ
#define IBLIS_POP_LIMIT __forceinline
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/event_view_types.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/event_view_types.ltcg.h"

// the enum checks, inlined here by link-time code generation
namespace bgs {
namespace protocol {
__forceinline bool EventOrder_IsValid(int value) {
  switch(value) {
    case 0:
    case 1:
      return true;
    default:
      return false;
  }
}
}
}

// 0x0000000141256D20
bool bgs::protocol::GetEventOptions::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:bgs.protocol.GetEventOptions)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional uint64 fetch_from = 1;
      case 1: {
        if (tag == 8) {
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &fetch_from_)));
          set_has_fetch_from();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(16)) goto parse_fetch_until;
        break;
      }

      // optional uint64 fetch_until = 2;
      case 2: {
        if (tag == 16) {
         parse_fetch_until:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &fetch_until_)));
          set_has_fetch_until();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_max_events;
        break;
      }

      // optional uint32 max_events = 3;
      case 3: {
        if (tag == 24) {
         parse_max_events:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &max_events_)));
          set_has_max_events();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(32)) goto parse_order;
        break;
      }

      // optional .bgs.protocol.EventOrder order = 4;
      case 4: {
        if (tag == 32) {
         parse_order:
          int value;
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   int, ::google::protobuf::internal::WireFormatLite::TYPE_ENUM>(
                 input, &value)));
          if (::bgs::protocol::EventOrder_IsValid(value)) {
            set_order(static_cast< ::bgs::protocol::EventOrder >(value));
          } else {
            mutable_unknown_fields()->AddVarint(4, value);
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
  // @@protoc_insertion_point(parse_success:bgs.protocol.GetEventOptions)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:bgs.protocol.GetEventOptions)
  return false;
#undef DO_
}
